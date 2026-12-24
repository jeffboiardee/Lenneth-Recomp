#!/usr/bin/env python3
"""Downloads the Khronos EGL and OpenGL ES headers into <folder>/EGL, KHR, GLES, GLES2, GLES3.

For macOS, whose ANGLE (from Electron) comes without headers. The commits are the ones MSYS2's egl-headers
(1.5.r284.3ae2b7c) and gles-headers (3.2.r1065.7fc154c) packages are made from, which the Windows build uses
(native_port/win/fetch_angle.py), so every platform compiles against the same headers.

Usage: fetch_khronos_headers.py <folder>
"""
import os
import sys
import time
import urllib.request

EGL = ('https://raw.githubusercontent.com/KhronosGroup/EGL-Registry/3ae2b7c48690d2ce13cc6db3db02dfc0572be65e/api/',
       ['EGL/egl.h', 'EGL/eglext.h', 'EGL/eglplatform.h', 'KHR/khrplatform.h'])
GLES = ('https://raw.githubusercontent.com/KhronosGroup/OpenGL-Registry/7fc154cefa5a57702ff401ce2f9256178c7525dd/api/',
        ['GLES/gl.h', 'GLES/glext.h', 'GLES/glplatform.h', 'GLES/egl.h',
         'GLES2/gl2.h', 'GLES2/gl2ext.h', 'GLES2/gl2platform.h',
         'GLES3/gl3.h', 'GLES3/gl31.h', 'GLES3/gl32.h', 'GLES3/gl3platform.h'])


def fetch(url):
    for attempt in range(4):
        try:
            with urllib.request.urlopen(url, timeout=60) as r:
                return r.read()
        except OSError:
            if attempt == 3:
                raise
            time.sleep(2 ** attempt)


def main():
    out = sys.argv[1]
    for base, names in (EGL, GLES):
        for name in names:
            path = os.path.join(out, name)
            os.makedirs(os.path.dirname(path), exist_ok=True)
            with open(path, 'wb') as f:
                f.write(fetch(base + name))
            print(name)


if __name__ == '__main__':
    main()
