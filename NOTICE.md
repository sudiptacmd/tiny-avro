# Credits

tiny-avro is an independent GPL-3.0-only project. See LICENSE.

The normal and AltGr key tables in src/maps.rs were extracted from
[OpenBangla Keyboard](https://github.com/OpenBangla/OpenBangla-Keyboard/tree/ad7eb41f37744a161e5378223c4b123629c90571/data)
(GPLv3), reordered by ASCII code and stripped of layout graphics.
The layout metadata credits Shabab Mustafa for Probhat and Munir Optima,
Bangladesh Computer Council for National, OmicronLab for Avro Easy
and The Safeworks for Borno.

[Okkhor](https://github.com/gulshan/okkhor) supplies the Avro Phonetic rules.
[Poriborton](https://github.com/OpenBangla/poriborton) supplies Unicode to
Bijoy 2000 conversion. See licenses/ for third-party notices and Cargo.lock
for pinned versions. Fonts are supplied by the operating system or user.

The Bengali অ outline in the app icon was extracted from Noto Sans Bengali
Bold, copyright 2025 The Noto Project Authors. See
[the SIL Open Font License](licenses/noto-bengali.txt). The app ships the
icon as artwork and uses the system fonts for text.

The x86-64 AppImage uses the [AppImage type 2 runtime](https://github.com/AppImage/type2-runtime/tree/fedfad5).
Run the AppImage with `--appimage-help` for runtime dependency licenses.
The AppImage uses the desktop's IBus and GLib libraries.
