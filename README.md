<p align="center"><img src="assets/tiny-avro.png" width="92" alt="tiny-avro"></p>
<h1 align="center">tiny-avro</h1>
<p align="center">A lightweight, offline Bengali keyboard for Windows and Linux</p>
<p align="center"><strong>ami banglay gan gai</strong> → <strong>আমি বাংলায় গান গাই</strong></p>

## Download v0.1.2

| Platform | Installer | Alternative |
| --- | --- | --- |
| Windows 10 or 11 x64 | [Windows setup][setup] | [Portable ZIP][zip] |
| Linux x86-64 with IBus | [Debian / Ubuntu package][deb] | [AppImage][appimage] · [Linux tarball][tar] |

[All releases](https://github.com/sudiptacmd/tiny-avro/releases) · [SHA-256 checksums][sums] · [GPLv3](LICENSE)

[setup]: https://github.com/sudiptacmd/tiny-avro/releases/download/v0.1.2/tiny-avro-setup-x64.exe
[zip]: https://github.com/sudiptacmd/tiny-avro/releases/download/v0.1.2/tiny-avro-windows-x64.zip
[deb]: https://github.com/sudiptacmd/tiny-avro/releases/download/v0.1.2/tiny-avro_0.1.1_amd64.deb
[tar]: https://github.com/sudiptacmd/tiny-avro/releases/download/v0.1.2/tiny-avro-linux-x64.tar.gz
[appimage]: https://github.com/sudiptacmd/tiny-avro/releases/download/v0.1.2/tiny-avro-x86_64.AppImage
[sums]: https://github.com/sudiptacmd/tiny-avro/releases/download/v0.1.2/SHA256SUMS

**v0.1.2 updates the [Linux AppImage][appimage] only.** It used 88.6% less private memory in our [idle tests](#testing-responsiveness-and-resource-use). The Debian package and Linux tarball remain at v0.1.1, and the Windows downloads remain at v0.1.0.

## Install and type

| Windows 11 · Setup | Debian 12 · APT |
| --- | --- |
| [![Install tiny-avro on Windows 11 and type in Notepad](assets/windows.gif)][windows-demo] | [![Install tiny-avro on Debian 12 and type in Mousepad](assets/linux.gif)][linux-demo] |
| [Watch Windows setup (MP4)][windows-demo] | [Watch Debian setup (MP4)][linux-demo] |

**[Watch the portable AppImage demo (MP4)][portable-demo]** to run tiny-avro without installing a package.

These recordings show the public downloads in Windows 11 Enterprise LTSC and Debian 12 Xfce VMs.
Look for the green **অ** icon, then use **Ctrl+Alt+B** to switch between Bengali and English.
The recordings show Windows v0.1.0 and Linux v0.1.1. The AppImage launch steps are unchanged in v0.1.2.

[windows-demo]: https://raw.githubusercontent.com/sudiptacmd/tiny-avro/main/recordings/tiny-avro-windows11.mp4
[linux-demo]: https://raw.githubusercontent.com/sudiptacmd/tiny-avro/main/recordings/tiny-avro-linux-install.mp4
[portable-demo]: https://raw.githubusercontent.com/sudiptacmd/tiny-avro/main/recordings/tiny-avro-appimage.mp4

## Start typing

Select tiny-avro on Linux or run tiny-avro.exe on Windows. Start with a US
English keyboard layout. Bangla mode starts enabled.

- **Ctrl+Alt+B** switches between Bangla and English.
- On Linux, open the IBus input-source menu on the desktop panel and toggle
  **Bangla**. The shortcut works while tiny-avro is the selected input source
  in an IBus-aware application. Panel controls depend on desktop IBus support.
- On Windows, left-click the notification icon to toggle. Right-click to
  change the layout, toggle Bijoy or quit.
- Type **ami bangla** for **আমি বাংলা**. Try **kSh** for **ক্ষ**.
  Capitalization matters. Backspace revises the current word. Escape cancels it.
  Space, Enter, Tab and navigation keys finish a word and retain their usual
  action. The composition buffer holds up to 128 keystrokes at a time.
- For fixed layouts use Shift and Right Alt (AltGr) for alternate symbols.
  Some desktop shortcuts can intercept these keys.

The menu offers Avro Phonetic, Probhat, National (Jatiya), Avro Easy,
Munir Optima and Borno. Fixed layouts use logical Unicode order, with
hasanta plus a vowel sign producing an independent vowel. The app does
not implement dictionary suggestions or every Avro typing automation.

Unicode is the default. **Bijoy 2000 (ANSI)** emits legacy font codes as
text. Select a compatible font such as SutonnyMJ in the destination app.
For example, আমি becomes Avwg. The preview stays in Unicode. Some Unicode
characters have no legacy equivalent, including ৄ, which remains Unicode.

## Linux

Requires IBus and a Bengali font. For a source build install Rust with Cargo,
a C compiler, make, pkg-config and IBus development headers. On Arch the
headers ship with ibus. On Debian use libibus-1.0-dev.

The Linux builds require x86-64, IBus, glibc 2.34+ and GLib 2.70+.
Choose either the portable AppImage or a system installation.

### Portable AppImage

With IBus running, download the [AppImage][appimage] and run these commands
from the download directory.

```sh
chmod +x tiny-avro-x86_64.AppImage
./tiny-avro-x86_64.AppImage
```

It registers and selects tiny-avro for the current IBus session. Leave the
process running while typing. Relaunch it after signing in or restarting IBus.
The v0.1.2 AppImage caches the engine and icon in
`$XDG_CACHE_HOME/tiny-avro/appimage` (normally `~/.cache/tiny-avro/appimage`).
It releases the FUSE mount after startup and keeps only the keyboard running.
The cache takes about 400 KiB on disk. You can delete it after quitting.

If FUSE is unavailable or the cache cannot run executables, use `./tiny-avro-x86_64.AppImage --appimage-extract-and-run`.
Use a system installation for a permanent desktop launcher and input source.

### System installation

- **Debian or Ubuntu** — run `sudo apt install ./tiny-avro_0.1.1_amd64.deb` in the download folder.
- **Other distributions** — extract the tarball, open the extracted directory and run `sudo make install`.
- **From source** — run `make linux` followed by `sudo make install`.

Log out and back in, then add **Bengali →
tiny-avro** in GNOME Keyboard settings or the Input Method tab in ibus-setup.
On other desktops enable IBus as the session input method first.

On Xfce with IBus running, you can also run `ibus restart` after installation,
wait for the panel icon to return, then run `ibus engine tiny-avro`.

The tiny-avro launcher asks IBus to select the engine. On GNOME you can
also select it from the input-source menu.

To uninstall, deselect the engine, then run `sudo apt remove tiny-avro` for
the Debian package or `sudo make uninstall` from the original build or tarball directory.

## Windows

Run the per-user installer and open **tiny-avro** from the Start menu.
For a portable installation, extract the ZIP and run `tiny-avro.exe` beside
`settings.ini`. Both Windows downloads are unsigned. The green অ icon indicates
Bangla mode and the slate A indicates English. Quit from the tray before
upgrading or uninstalling. The installer preserves your settings. A floating preview appears near the caret or mouse pointer.
Finish words before clicking elsewhere or changing modes. Moving focus can
discard the preview, and clicking in the same field can move the insertion point.
Programs that ignore simulated Unicode input or run elevated may not accept text.

The Windows app uses a low-level keyboard hook and SendInput. It does not
log or transmit keystrokes. Standard password edit controls are bypassed,
but custom fields and browser password forms may be indistinguishable from
ordinary fields. **Switch to English before entering secrets** to avoid
showing them in the preview. Linux honors password and private input hints.

To cross-build from Linux, install an x86_64 MinGW-w64 compiler (tested
with LLVM-MinGW), run `rustup target add x86_64-pc-windows-gnu` and
`make windows`. Find the executable in target/.

## Preferences

On Windows, choose **Edit settings** from the tray menu. On Linux, create
`~/.config/tiny-avro/settings.ini` using the example below. Restart the app or IBus to reload.
Menu changes last for the current session.

```ini
hotkey=Ctrl+Shift+K
layout=National (Jatiya)
output=Bijoy
```

Use a letter or digit plus Ctrl or Alt, optionally with Shift. Use the exact
layout names above. Output accepts Unicode or Bijoy.

Watch **Ctrl+Alt+J** switch between Bijoy 2000 and English on
[Windows 11](https://raw.githubusercontent.com/sudiptacmd/tiny-avro/main/recordings/tiny-avro-windows11-bijoy.mp4)
or [Linux AppImage](https://raw.githubusercontent.com/sudiptacmd/tiny-avro/main/recordings/tiny-avro-appimage-bijoy.mp4).
Both clips use a regular font so you can see the legacy codes. Typing `ami`
three times with two switches produces `Avwg ami Avwg`.

## Building release packages

Use the Linux and MinGW prerequisites above, including MinGW windres.
Install NSIS, Python 3, GNU tar, binutils, curl, desktop-file-utils and squashfs-tools, then run
`make linux setup` and `sh package.sh`. Find the packages and checksums in
`target/`. To regenerate the icons from the SVGs, run `make icons` with
librsvg and ImageMagick installed.

For just the AppImage, run `make appimage`. The packaging script verifies the
runtime checksum before combining it with the Linux engine. To build offline,
place the matching type 2 runtime at `target/runtime-x86_64` first.

## Tests

Run `make test` for engine tests. After `make linux`, run
`dbus-run-session -- sh tests/session.sh` with Python 3, PyGObject and IBus
introspection installed. After `make appimage`, use `dbus-run-session -- sh tests/session.sh --appimage` to check portable registration and input. This exercises a temporary IBus daemon and input
context without changing the desktop keyboard. On a system with FUSE, run
`dbus-run-session -- sh tests/session.sh --mounted` to exercise normal AppImage
startup, verify the cached icon and check that the mount is released.

See [credits](NOTICE.md) and [GPLv3](LICENSE).

## Testing responsiveness and resource use

The v0.1.2 AppImage releases its FUSE helper at startup. Private memory
fell from 10,148 KiB to **1,152 KiB**, an **88.6% reduction**.

| Linux build | Private memory | CPU time over 60 idle seconds | Scheduled runs | Disk I/O |
| --- | ---: | ---: | ---: | ---: |
| AppImage v0.1.2 | **1,152 KiB** | 0 ms | 0 | 0 bytes |
| Debian package v0.1.1 | 1,304 KiB | 0 ms | 0 | 0 bytes |
| AppImage v0.1.1 including FUSE helper | 10,148 KiB | 0.079 ms | 1 | 0 bytes |

We tested the new AppImage and Debian package separately in the same Debian 12
Xfce VM. Each completed 20 language switches in Mousepad with no added delay
between the shortcut and the first key. After a quiet minute, both accepted
the next switch and word without dropping a character. The older AppImage
result comes from an earlier run. Memory varies by session. The AppImage
figures cover normal FUSE launches only.

On Windows 11, the installed app used **2.39 MiB of private commit** and
zero measured CPU cycles during a quiet minute in English mode.

[Read the process measurements and test conditions](recordings/measurements.txt).
The final section compares the v0.1.2 AppImage with the Debian package.

Run `dbus-run-session -- sh tests/session.sh --custom` to launch a temporary
IBus engine with Ctrl+Alt+J and Bijoy enabled. The test checks the previous
shortcut is unbound, verifies the legacy codes and sends characters directly
after switching. The normal test covers the default binding.

On Linux run `python3 tests/idle-linux.py PID 60` with the engine's PID.
On Windows build the independent sampler with
`x86_64-w64-mingw32-gcc -O2 tests/idle-windows.c -lpsapi -o monitor.exe`
and run `monitor.exe 60` while tiny-avro is running. Both helpers take
two process snapshots. Keep the editor focused and leave the machine alone
during the interval. For an active sample, run another interval while typing.

The keyboard stays resident to receive the first key without launching a
process. It uses the IBus event loop on Linux and a blocking Windows message
loop. Windows listens for focus changes only while a word is pending. There
is no idle polling timer. Desktop notifications, focus changes and input can
still wake it. A zero CPU sample does not imply zero memory or energy use.
Linux private resident memory excludes shared pages. Windows private commit
includes private allocations whether resident or paged out.
