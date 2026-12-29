#!/usr/bin/env python3
"""Packages a built valkyrie_game and the launcher into lenneth-recomp-<platform>-<version>.zip.

The archive holds one folder of the same name with the program, the libraries it needs that a player's system does
not have, the player README, the settings template and the licence notices. No game data: the program imports it
from the player's own APK files on the first start (native_port/src/game_data.cpp).

  The launcher (native_port/launcher) is LennethRecomp, the program players start; the game is LennethRecomp-Game
  beside it (without --launcher the game itself is LennethRecomp).

  windows-*: LennethRecomp.exe, LennethRecomp-Game.exe and the DLLs they load (found by following the imports through --lib-dir folders;
             DLLs in none of them are Windows' own).
  macos-*:   also a .dmg to install from. Lenneth Recomp.app, its dylibs in Contents/Frameworks (anything outside /usr/lib and /System), renamed
             to @rpath and ad-hoc signed.
  linux-*:   LennethRecomp and lib/ with SDL2, libpng and FFmpeg (RUNPATH $ORIGIN/lib); libc, libstdc++, X11 /
             Wayland and the OpenGL ES drivers (libEGL, libGLESv2) come from the system.

Usage: package_release.py --platform windows-x64 --version 1.0.0 --exe build/valkyrie_game.exe
                          [--launcher build/LennethRecomp.exe] --out dist [--lib-dir DIR ...] [--objdump llvm-objdump] [--licenses DIR ...]
"""
import argparse
import os
import re
import shutil
import stat
import subprocess
import sys
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
DOCS = [
    ('docs/release/README.md', 'README.md'),
    ('docs/release/THIRD_PARTY_NOTICES.md', 'THIRD_PARTY_NOTICES.md'),
    ('vp-settings-example.ini', 'vp-settings-example.ini'),
    ('LICENSE', 'LICENSE.txt'),
]
LINUX_BUNDLE = re.compile(r'^lib(SDL2-2\.0|png16|avcodec|avformat|avutil|swresample|swscale|c\+\+|c\+\+abi|unwind)\.so')


# sdl2-compat (what MSYS2's and Homebrew's "SDL2" packages now are): the SDL2 API over SDL3, which it loads at run
# time ("Failed loading SDL3 library" without it), so SDL3 is no import the dependency walk can see.
SDL3_NAMES = {'windows': 'SDL3.dll', 'macos': 'libSDL3.0.dylib', 'linux': 'libSDL3.so.0'}


def loads_sdl3(path, system):
    """True if the library at path is sdl2-compat (it names the SDL3 library it loads)."""
    if not re.search(r'SDL2', os.path.basename(path)):
        return False
    with open(path, 'rb') as f:
        return SDL3_NAMES[system].encode() in f.read()


def run(cmd, **kw):
    return subprocess.run(cmd, check=True, capture_output=True, text=True, **kw).stdout


def copy_docs(dest, licenses):
    for src, name in DOCS:
        path = os.path.join(ROOT, src)
        if os.path.exists(path):
            shutil.copy2(path, os.path.join(dest, name))
        else:
            print('note: no', src)
    # The launcher's fonts and libraries compiled into it (THIRD_PARTY_NOTICES.md).
    lic = os.path.join(dest, 'licenses')
    os.makedirs(lic, exist_ok=True)
    for src, name in (('LICENSE', 'LICENSE-lenneth-recomp.txt'),
                      ('native_port/launcher/fonts/OFL-Marcellus.txt', 'OFL-Marcellus.txt'),
                      ('native_port/launcher/fonts/OFL-Cinzel.txt', 'OFL-Cinzel.txt'),
                      ('native_port/third_party/imgui/LICENSE.txt', 'imgui-LICENSE.txt'),
                      ('native_port/resources/OCTICONS-LICENSE.txt', 'octicons-LICENSE.txt'),
                      ('native_port/third_party/qrcodegen/LICENSE.txt', 'qrcodegen-LICENSE.txt')):
        shutil.copy2(os.path.join(ROOT, src), os.path.join(lic, name))
    for folder in licenses:
        if os.path.isdir(folder):
            shutil.copytree(folder, os.path.join(dest, 'licenses'), dirs_exist_ok=True)


def find_in(dirs, name):
    for d in dirs:
        p = os.path.join(d, name)
        if os.path.isfile(p):
            return p
        for entry in os.listdir(d) if os.path.isdir(d) else []:
            if entry.lower() == name.lower():
                return os.path.join(d, entry)
    return None


# ---- Windows ----

def package_windows(programs, dest, lib_dirs, objdump):
    todo, seen = [], set()
    for src, name in programs:
        target = os.path.join(dest, name + '.exe')
        shutil.copy2(src, target)
        todo.append(target)
    while todo:
        binary = todo.pop()
        names = re.findall(r'DLL Name: (\S+)', run([objdump, '-p', binary]))
        if loads_sdl3(binary, 'windows'):
            names.append(SDL3_NAMES['windows'])
            if find_in(lib_dirs, SDL3_NAMES['windows']) is None:
                sys.exit('%s is sdl2-compat but no %s was found' % (binary, SDL3_NAMES['windows']))
        for name in names:
            if name.lower() in seen:
                continue
            seen.add(name.lower())
            path = find_in(lib_dirs, name)
            if path is None:
                continue  # a Windows DLL
            copy = os.path.join(dest, os.path.basename(path))
            shutil.copy2(path, copy)
            todo.append(copy)
            print('  +', os.path.basename(path))


# ---- macOS ----

def otool_deps(path):
    lines = run(['otool', '-L', path]).splitlines()[1:]
    return [l.strip().split(' (')[0] for l in lines if l.strip()]


def rpaths(path):
    out, found = run(['otool', '-l', path]).splitlines(), []
    for i, line in enumerate(out):
        if 'cmd LC_RPATH' in line:
            for nxt in out[i + 1:i + 4]:
                m = re.search(r'path (\S+)', nxt)
                if m:
                    found.append(m.group(1))
                    break
    return found


ICON = os.path.join(ROOT, 'native_port', 'resources', 'icon-512.png')  # made from resources/logo.png


def make_icns(path):
    """The app icon for macOS: an .iconset of the sizes Finder uses (sips), packed by iconutil."""
    iconset = path[:-len('.icns')] + '.iconset'
    os.makedirs(iconset, exist_ok=True)
    for size in (16, 32, 128, 256):
        for scale in (1, 2):
            px = size * scale
            name = 'icon_%dx%d%s.png' % (size, size, '@2x' if scale == 2 else '')
            run(['sips', '-z', str(px), str(px), ICON, '--out', os.path.join(iconset, name)])
    shutil.copy2(ICON, os.path.join(iconset, 'icon_512x512.png'))
    run(['iconutil', '-c', 'icns', iconset, '-o', path])
    shutil.rmtree(iconset)


def package_macos(programs, dest, lib_dirs):
    app = os.path.join(dest, 'Lenneth Recomp.app')
    macos, frameworks = os.path.join(app, 'Contents', 'MacOS'), os.path.join(app, 'Contents', 'Frameworks')
    os.makedirs(macos)
    os.makedirs(frameworks)
    resources = os.path.join(app, 'Contents', 'Resources')
    os.makedirs(resources)
    shutil.copy2(os.path.join(ROOT, 'vp-settings-example.ini'), resources)  # the launcher's settings template
    make_icns(os.path.join(resources, 'LennethRecomp.icns'))
    with open(os.path.join(app, 'Contents', 'Info.plist'), 'w') as f:
        f.write(INFO_PLIST.replace('@VERSION@', VERSION))
    mains = []
    for src, name in programs:
        main = os.path.join(macos, name)
        shutil.copy2(src, main)
        mains.append((main, rpaths(src)))

    def resolve(dep, owner_rpaths):
        if dep.startswith('@rpath/'):
            name = dep[len('@rpath/'):]
            for d in owner_rpaths + lib_dirs:
                p = os.path.join(d, name)
                if os.path.isfile(p):
                    return p
            return find_in(lib_dirs, name)
        if dep.startswith('@loader_path/') or dep.startswith('@executable_path/'):
            return find_in(lib_dirs, os.path.basename(dep))
        if os.path.isabs(dep):
            return dep if os.path.isfile(dep) else None
        return find_in(lib_dirs, os.path.basename(dep))  # ANGLE names itself ./libEGL.dylib

    main_paths = [m for m, _ in mains]
    todo, done = list(mains), {}
    while todo:
        binary, owner_rpaths = todo.pop()
        deps = otool_deps(binary)
        if loads_sdl3(binary, 'macos'):
            deps.append('@rpath/' + SDL3_NAMES['macos'])  # beside libSDL2 in Frameworks, where sdl2-compat looks
        for dep in deps:
            if dep.startswith('/usr/lib/') or dep.startswith('/System/'):
                continue
            name = os.path.basename(dep)
            if binary not in main_paths and name == os.path.basename(binary):
                continue  # the library's own id
            if name not in done:
                src = resolve(dep, owner_rpaths)
                if src is None:
                    sys.exit('cannot find %s (needed by %s)' % (dep, binary))
                copy = os.path.join(frameworks, name)
                shutil.copy2(os.path.realpath(src), copy)
                os.chmod(copy, 0o755)
                run(['install_name_tool', '-id', '@rpath/' + name, copy])
                done[name] = copy
                todo.append((copy, rpaths(src) + [os.path.dirname(os.path.realpath(src))]))
                print('  +', name)
            if dep != '@rpath/' + name:
                run(['install_name_tool', '-change', dep, '@rpath/' + name, binary])
    for main, exe_rpaths in mains:
        for p in exe_rpaths:
            run(['install_name_tool', '-delete_rpath', p, main])
        run(['install_name_tool', '-add_rpath', '@executable_path/../Frameworks', main])
        run(['codesign', '--force', '--sign', '-', main])
    for lib in done.values():
        for p in rpaths(lib):
            run(['install_name_tool', '-delete_rpath', p, lib])
        run(['install_name_tool', '-add_rpath', '@loader_path', lib])
    # Ad-hoc signatures (Apple silicon runs nothing unsigned); install_name_tool invalidated the old ones.
    for lib in done.values():
        run(['codesign', '--force', '--sign', '-', lib])
    run(['codesign', '--force', '--sign', '-', app])


INFO_PLIST = """<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
  <key>CFBundleName</key><string>Lenneth Recomp</string>
  <key>CFBundleDisplayName</key><string>Lenneth Recomp</string>
  <key>CFBundleIdentifier</key><string>io.github.lenneth-recomp</string>
  <key>CFBundleExecutable</key><string>LennethRecomp</string>
  <key>CFBundleIconFile</key><string>LennethRecomp</string>
  <key>CFBundlePackageType</key><string>APPL</string>
  <key>CFBundleShortVersionString</key><string>@VERSION@</string>
  <key>CFBundleVersion</key><string>@VERSION@</string>
  <key>LSMinimumSystemVersion</key><string>14.0</string>
  <key>NSHighResolutionCapable</key><true/>
  <key>LSApplicationCategoryType</key><string>public.app-category.role-playing-games</string>
</dict>
</plist>
"""


# ---- Linux ----

DESKTOP_ENTRY = """[Desktop Entry]
Type=Application
Name=Lenneth Recomp
Comment=VALKYRIE PROFILE: LENNETH, recompiled for the desktop
Exec=LennethRecomp
Icon=lenneth-recomp
Terminal=false
Categories=Game;RolePlaying;
"""


def package_linux(programs, dest, lib_dirs):
    libdir = os.path.join(dest, 'lib')
    os.makedirs(libdir)
    # The icon and a desktop entry: install-desktop-entry.sh puts them in the user's menu.
    shutil.copy2(ICON, os.path.join(dest, 'lenneth-recomp.png'))
    with open(os.path.join(dest, 'lenneth-recomp.desktop'), 'w') as f:
        f.write(DESKTOP_ENTRY)
    script = os.path.join(dest, 'install-desktop-entry.sh')
    with open(script, 'w') as f:
        f.write(INSTALL_DESKTOP)
    os.chmod(script, 0o755)
    for src, name in programs:
        target = os.path.join(dest, name)
        shutil.copy2(src, target)
        bundle_linux_libs(src, libdir, lib_dirs)
        run(['patchelf', '--set-rpath', '$ORIGIN/lib', target])


INSTALL_DESKTOP = """#!/bin/sh
# Adds Lenneth Recomp (this folder) to your applications menu, with its icon. Run it again after moving the folder.
set -e
here="$(cd "$(dirname "$0")" && pwd)"
apps="${XDG_DATA_HOME:-$HOME/.local/share}/applications"
icons="${XDG_DATA_HOME:-$HOME/.local/share}/icons/hicolor/512x512/apps"
mkdir -p "$apps" "$icons"
cp "$here/lenneth-recomp.png" "$icons/lenneth-recomp.png"
sed -e "s|^Exec=.*|Exec=\\"$here/LennethRecomp\\"|" -e "s|^Icon=.*|Icon=$icons/lenneth-recomp.png|" \\
    "$here/lenneth-recomp.desktop" > "$apps/lenneth-recomp.desktop"
echo "Added Lenneth Recomp to $apps"
"""


def bundle_linux_libs(exe, libdir, lib_dirs):
    env = dict(os.environ)
    env['LD_LIBRARY_PATH'] = os.pathsep.join(lib_dirs + [env.get('LD_LIBRARY_PATH', '')])
    for line in run(['ldd', exe], env=env).splitlines():
        m = re.match(r'\s*(\S+) => (\S+)', line)
        if not m or not LINUX_BUNDLE.match(m.group(1)):
            continue
        copy = os.path.join(libdir, m.group(1))
        if os.path.exists(copy):
            continue
        shutil.copy2(os.path.realpath(m.group(2)), copy)
        os.chmod(copy, 0o755)
        run(['patchelf', '--set-rpath', '$ORIGIN', copy])
        print('  +', m.group(1))
        if loads_sdl3(copy, 'linux'):
            name = SDL3_NAMES['linux']
            src = find_in(lib_dirs + [os.path.dirname(m.group(2))], name)
            if src is None:
                sys.exit('%s is sdl2-compat but no %s was found' % (m.group(1), name))
            shutil.copy2(os.path.realpath(src), os.path.join(libdir, name))
            os.chmod(os.path.join(libdir, name), 0o755)
            print('  +', name)


# ---- archive ----

def make_dmg(folder, dmg_path):
    """The macOS disk image: the app, a link to Applications to drag it onto, the README and the notices. Made before
    portable.txt is written: an installed copy keeps the player's files in their user data folder."""
    link = os.path.join(folder, 'Applications')
    os.symlink('/Applications', link)
    try:
        run(['hdiutil', 'create', '-volname', 'Lenneth Recomp', '-srcfolder', folder, '-fs', 'HFS+', '-format', 'UDZO',
             '-ov', dmg_path])
    finally:
        os.remove(link)

def make_zip(folder, zip_path):
    base = os.path.dirname(folder)
    with zipfile.ZipFile(zip_path, 'w', zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        for dirpath, dirnames, filenames in os.walk(folder):
            dirnames.sort()
            rel_dir = os.path.relpath(dirpath, base).replace(os.sep, '/')
            info = zipfile.ZipInfo(rel_dir + '/')
            info.external_attr = (stat.S_IFDIR | 0o755) << 16
            z.writestr(info, '')
            for name in sorted(filenames):
                path = os.path.join(dirpath, name)
                info = zipfile.ZipInfo.from_file(path, rel_dir + '/' + name)
                mode = os.stat(path).st_mode
                executable = mode & 0o111 or name.endswith(('.exe', '.dll', '.dylib')) or '.so' in name
                info.external_attr = (stat.S_IFREG | (0o755 if executable else 0o644)) << 16
                info.compress_type = zipfile.ZIP_DEFLATED
                with open(path, 'rb') as f:
                    z.writestr(info, f.read())


def main():
    global VERSION
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--platform', required=True)
    ap.add_argument('--version', required=True)
    ap.add_argument('--exe', required=True, help='the game (valkyrie_game)')
    ap.add_argument('--launcher', help='the launcher (LennethRecomp from native_port/launcher)')
    ap.add_argument('--out', required=True)
    ap.add_argument('--lib-dir', action='append', default=[])
    ap.add_argument('--licenses', action='append', default=[])
    ap.add_argument('--objdump', default='llvm-objdump')
    a = ap.parse_args()
    VERSION = a.version
    name = 'lenneth-recomp-%s-%s' % (a.platform, a.version)
    os.makedirs(a.out, exist_ok=True)
    dest = os.path.join(os.path.abspath(a.out), name)
    shutil.rmtree(dest, ignore_errors=True)
    os.makedirs(dest)
    lib_dirs = [os.path.abspath(d) for d in a.lib_dir]
    print('packaging', name)
    programs = [(a.launcher, 'LennethRecomp'), (a.exe, 'LennethRecomp-Game')] if a.launcher else [(a.exe, 'LennethRecomp')]
    if a.platform.startswith('windows'):
        package_windows(programs, dest, lib_dirs, a.objdump)
    elif a.platform.startswith('macos'):
        package_macos(programs, dest, lib_dirs)
    elif a.platform.startswith('linux'):
        package_linux(programs, dest, lib_dirs)
    else:
        sys.exit('unknown platform ' + a.platform)
    copy_docs(dest, a.licenses)
    if a.platform.startswith('macos'):
        dmg_path = os.path.join(os.path.abspath(a.out), name + '.dmg')
        make_dmg(dest, dmg_path)
        print('wrote', dmg_path, '(%d MB)' % (os.path.getsize(dmg_path) >> 20))
    # Portable by default: the player's files stay in this folder (native_port/src/user_paths.cpp).
    with open(os.path.join(dest, 'portable.txt'), 'w', newline='\n') as f:
        f.write(PORTABLE_TEXT)
    zip_path = os.path.join(os.path.abspath(a.out), name + '.zip')
    make_zip(dest, zip_path)
    print('wrote', zip_path, '(%d MB)' % (os.path.getsize(zip_path) >> 20))


PORTABLE_TEXT = (
    "Lenneth Recomp keeps its settings, saves, logs, game data and imported audio in this folder (save, game-data,\n"
    "custom-* and vp-settings.ini) while this file is here.\n"
    "Delete it, or switch Portable off in the launcher's Game Files page, to use your user data folder instead.\n")

VERSION = ''
if __name__ == '__main__':
    main()
