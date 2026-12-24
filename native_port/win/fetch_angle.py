#!/usr/bin/env python3
"""Downloads MSYS2's ANGLE (libEGL / libGLESv2 and headers) into a folder of its own, without installing it in MSYS2.

Usage: fetch_angle.py <output folder> [x86_64|aarch64]    Does nothing when the pinned version is already there.
x86_64 (the default) unpacks the clang64 packages into <output>/clang64-root/clang64; aarch64 (Windows on ARM) the
clangarm64 packages into <output>/clangarm64-root/clangarm64.
"""
import hashlib
import os
import subprocess
import sys

REPOS = {'x86_64': 'clang64', 'aarch64': 'clangarm64'}
# The x64 ANGLE build was made with clang 20: a newer one needs a newer libc++.dll than an MSYS2 of that age has.
PINNED = {
    'x86_64': {
        'mingw-w64-clang-x86_64-angleproject-2.1.r25748.890b5d8f-1-any.pkg.tar.zst':
            'eb8ed362054cb2337b3ab189ff8428cfba7f7f92ab30d82a1ddcc95c3d0c68e1',
        'mingw-w64-clang-x86_64-egl-headers-1.5.r284.3ae2b7c-1-any.pkg.tar.zst':
            'b40c07b8010eadd892fbfa51d93de959da9ded6a5c84f81a0e89b89911b1c8b1',
        'mingw-w64-clang-x86_64-gles-headers-3.2.r1065.7fc154c-1-any.pkg.tar.zst':
            '7b3a1b4402ea4c3dd48d79d21272437a9ec3cdb4c123179c5fd59bb1d9b73e16',
    },
    'aarch64': {
        'mingw-w64-clang-aarch64-angleproject-2.1.r25748.890b5d8f-6-any.pkg.tar.zst':
            '54ba86b159d75ce3d140250cdb85a66af2cdae6b799be6c38e248495b9c9cbd4',
        'mingw-w64-clang-aarch64-egl-headers-1.5.r284.3ae2b7c-1-any.pkg.tar.zst':
            '4570b61ae66789772e9f9fe9164d8870006c6bd6825f07340e376911d54f14f0',
        'mingw-w64-clang-aarch64-gles-headers-3.2.r1065.7fc154c-1-any.pkg.tar.zst':
            'da7bfb6d445a3dc7d37e81eb2d01683c12716730436ca384fd48371cefff9f3b',
    },
}


def main():
    out = os.path.abspath(sys.argv[1])
    arch = sys.argv[2] if len(sys.argv) > 2 else 'x86_64'
    if arch not in REPOS:
        sys.exit('architecture must be x86_64 or aarch64, not ' + arch)
    repo, packages = REPOS[arch], PINNED[arch]
    base = 'https://repo.msys2.org/mingw/%s/' % repo
    pkg, root = os.path.join(out, 'pkg'), os.path.join(out, repo + '-root')
    stamp = os.path.join(out, 'angle.stamp' if arch == 'x86_64' else repo + '-angle.stamp')
    wanted = '\n'.join(packages.values())
    if os.path.exists(stamp) and open(stamp).read() == wanted:
        return
    os.makedirs(pkg, exist_ok=True)
    os.makedirs(root, exist_ok=True)
    msys_bin = os.path.join(os.environ.get('MSYS2_ROOT', 'C:/msys64'), 'usr', 'bin')
    env = dict(os.environ, PATH=msys_bin + os.pathsep + os.environ['PATH'])
    for name, digest in packages.items():
        path = os.path.join(pkg, name)
        if not os.path.exists(path):
            print('downloading', name)
            curl = os.path.join(os.environ.get('SystemRoot', 'C:/Windows'), 'System32', 'curl.exe')  # part of Windows
            subprocess.run([curl, '-fL', '--retry', '3', '-o', path + '.part', base + name], check=True)
            os.replace(path + '.part', path)
        with open(path, 'rb') as f:
            if hashlib.sha256(f.read()).hexdigest() != digest:
                os.remove(path)
                sys.exit('checksum mismatch, removed: ' + path)
        # Relative paths: MSYS2's tar takes "C:" for a host name.
        subprocess.run([os.path.join(msys_bin, 'tar.exe'), '--zstd', '-xf', '../pkg/' + name, repo],
                       cwd=root, env=env, check=True)
    with open(stamp, 'w') as f:
        f.write(wanted)


main()
