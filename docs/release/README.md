# Lenneth Recomp

A native PC and Mac version of **VALKYRIE PROFILE: LENNETH** for Android, made by statically recompiling the
Android game's code. It runs on Windows, macOS and Linux without an emulator.

**No game files are included.** You need your own copy of the Android game, bought on Google Play. Lenneth
Recomp is not affiliated with or endorsed by Square Enix.

## What you need

- The Android game **VALKYRIE PROFILE: LENNETH** from Google Play (the Square Enix release,
  `com.square_enix.android_googleplay.ValkyrieProfilew`), installed on an Android phone or tablet.
- Two of its APK files, copied to your computer:
  - `split_config.arm64_v8a.apk` (the game's code, about 11 MB)
  - `split_assetPack.apk` (the game's data, about 930 MB)

  An `.apks`, `.xapk` or `.apkm` bundle that holds both also works (not the older, encrypted `.apkm` files). The assets can also come from the
  game's `.obb` expansion file (`Android/obb/<package>/` on the phone).

Other releases are not supported (for example the Japanese release or an older version). Lenneth Recomp checks the
files and tells you if they are not the right ones.

### Getting the APK files from your device

With USB debugging turned on, and [Android platform tools](https://developer.android.com/tools/releases/platform-tools)
(`adb`) on your computer:

```
adb shell pm path com.square_enix.android_googleplay.ValkyrieProfilew
```

This prints one line per APK, such as `package:/data/app/.../split_assetPack.apk`. Copy each file with
`adb pull <path>` (the path without `package:`). A file manager or backup app that exports split APKs works too.

### Importing straight from your phone

The launcher can do this for you: the **Connect with USB (recommended)** and **Connect via Wi-Fi** tabs under
**02 Game Files > Android game** (APK files go in the **Import APK file** tab). It needs `adb` from Google's
[SDK Platform-Tools](https://developer.android.com/tools/releases/platform-tools) (found on your PATH, in the Android
SDK, or in a `platform-tools` folder beside the launcher; the launcher can also download it into its data folder) and
Developer options on the phone (Settings > About phone: tap Build number 7 times). Then either:

- **Connect with USB (recommended):** turn on Developer options > USB debugging, connect the cable and allow USB debugging on the
  phone; or
- **Connect via Wi-Fi** (Android 11 or newer): on the phone, turn on Developer options > Wireless debugging (it must
  stay on), tap Pair device with QR code, and scan the code the launcher shows (or use Pair device with pairing code).
  The phone must be on the same Wi-Fi network as the computer, not mobile data or a guest network; a VPN on the
  computer can also block it (the launcher's **Restart adb** button helps after turning one off).

Choose the phone and click **Copy and import**: the APK files (about 900 MB) are copied into a temporary folder,
imported, then deleted.

## Installing

1. Download the zip for your system from the Releases page and unzip it to a folder you can write to, for example
   `Documents\Lenneth Recomp` or your Desktop (not `Program Files`).
   On macOS you can instead open the `.dmg` and drag **Lenneth Recomp** onto **Applications**.
2. Start **Lenneth Recomp**: `LennethRecomp.exe` on Windows, `Lenneth Recomp.app` on macOS, `LennethRecomp` on Linux.
   This opens the launcher.
3. In the launcher, open **02 Game Files**, click **Choose APK files**, select both APK files (or the `.apks` /
   `.xapk` / `.apkm` bundle) and click **Import game data**. This copies about 1 GB once; afterwards you can delete the APK
   files. (APK files put in the same folder as the program are found on their own.)
4. Optional: choose your own Valkyrie Profile PS1 disc images (`.cue`/`.bin` or `.iso`; convert a `.chd` with
   `chdman extractcd` first) and click **Import PS1 audio** for the original sound effects and music (US discs) and
   the Japanese voices (Japanese discs). The music takes a few minutes.
5. Go back to **01 Play** and click **Play**.

The launcher's other pages (Display, Audio, Gameplay, Cheats) change `vp-settings.ini`; your settings are saved when
you start the game. `LennethRecomp-Game` is the game itself and can also be started directly.

### Where your files are kept

Lenneth Recomp is **portable**: settings, saves, logs, game data and imported audio all stay in the folder you
unzipped (the `portable.txt` file there turns this on). Copy or move the whole folder to take everything with you.

| Folder              | What is in it                                                     |
|---------------------|-------------------------------------------------------------------|
| `save`              | Save files, achievements, the launcher's choices                  |
| `save/logs`         | `game.log` (the last time you played), `game-previous.log`, `crash.log` |
| `game-data`         | The game data imported from your APK files                        |
| `custom-sfx`, `custom-bgm`, `custom-undub`, `custom-voices` | Imported PS1 audio, or your own files |
| `vp-settings.ini`   | Your settings                                                     |

The launcher's **Game Files** page lists these folders (`./` is the game's folder); click one to open it. To keep your files in your user
folder instead, switch **Portable** off there (it offers to move your files), or delete `portable.txt`:

| System  | User folder                                                                    |
|---------|--------------------------------------------------------------------------------|
| Windows | `%APPDATA%\ValkyrieProfileRecomp` (game data in `%LOCALAPPDATA%\ValkyrieProfileRecomp`) |
| macOS   | `~/Library/Application Support/ValkyrieProfileRecomp`                          |
| Linux   | `~/.local/share/ValkyrieProfileRecomp`                                         |

A copy installed from the macOS `.dmg` is not portable: it keeps everything in the user folder.

If the folder can't be written to (for example under `Program Files`), the user folder is used automatically.

### Updates

When it starts, the launcher checks GitHub for a newer release. Under **Play > Updates** it then downloads the zip for
your system, checks it against the release's `SHA256SUMS.txt`, and replaces the program files. Your saves,
settings, `game-data`, imported audio and `portable.txt` are kept as they are. Restart the launcher to use the new
version (the old files, kept as `*.update-old` until then, are removed at that start). Switch off **Install updates
automatically** to choose when (**Update now**), or **Check for updates when the launcher starts** to check only by
hand (the button at the bottom). A copy that can't write to its own folder (for example under `Program Files`)
can't update itself: download the new zip instead.

### Opening it the first time

The program isn't signed with a paid certificate, so your system may warn you the first time:

- **Windows:** if SmartScreen says "Windows protected your PC", click **More info**, then **Run anyway**.
- **macOS:** if macOS says the app can't be opened, open **System Settings > Privacy & Security**, scroll down and
  click **Open Anyway** next to Lenneth Recomp. If macOS says the app is damaged, run
  `xattr -dr com.apple.quarantine "/path/to/Lenneth Recomp.app"` in Terminal once. (Until then macOS may also run
  the app from a temporary read-only copy, and your files go to the user folder instead of the unzipped folder.)
- **Linux:** make sure OpenGL ES drivers are installed (Debian/Ubuntu: `sudo apt install libegl1 libgles2`;
  Fedora: `sudo dnf install mesa-libEGL mesa-libGLES`). Start `./LennethRecomp` from its folder; run
  `./install-desktop-entry.sh` once to add it to your applications menu with its icon. The launcher also uses
  `curl` (update checks) and `zenity` or `kdialog` (the file pickers); most desktops have them, otherwise install
  them with your package manager.

## Playing

Keyboard, mouse (the touch screen) and game controllers all work.

| Game button | Keyboard          | Controller        |
|-------------|-------------------|-------------------|
| Move        | Arrow keys        | D-pad / left stick |
| Cross       | X                 | South (Xbox A)    |
| Circle      | Z                 | East (Xbox B)     |
| Square      | A                 | West (Xbox X)     |
| Triangle    | S                 | North (Xbox Y)    |
| L1 / R1     | Page Up / Page Down | Bumpers         |
| Start       | Space             | Start / Menu      |
| Select      | Left Alt          | Back / View       |

Menus also take Return (confirm), Escape (back) and Tab (next button). F11 or Alt+Return toggles fullscreen.

### Settings

Most settings are in the launcher and in the game: **Options > Display & Voices** and **Options > Cheats & Unlocks**,
on the title screen or from the camp menu. Everything else (key bindings and the rest) is in `vp-settings.ini`; the
comments in `vp-settings-example.ini` explain each setting.

### Optional extras

- **Custom music:** put mp3, wav, flac or ogg files named `bgm-01` ... `bgm-75` in `custom-bgm`.
- **PS1 audio:** imported from your own discs in the launcher (Game Files), or by dropping the disc images onto the
  game window. **Audio** in the launcher turns the PS1 music and sound effects and the Japanese voices on and off.

## Problems

Check the Issues page of the project on GitHub, and open a new issue if your problem isn't there. Please say
which system you use, which Lenneth Recomp version (it's in the zip file's name) and what happened, and attach
`game.log` (and `crash.log` if there is one) from the log folder (launcher: Game Files > Log files).

## Legal

Lenneth Recomp contains no game data and no game assets; its program code is partly generated from the Android game's
code. It works only with a copy of the game you own.
VALKYRIE PROFILE is a registered trademark of Square Enix Holdings Co., Ltd. This project is not affiliated with,
endorsed by or sponsored by Square Enix. Lenneth Recomp itself is under the MIT License
(`licenses/LICENSE-lenneth-recomp.txt`); the libraries included with the program and their licences are listed in
`THIRD_PARTY_NOTICES.md`.
