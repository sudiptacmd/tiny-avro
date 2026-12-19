WINDRES ?= x86_64-w64-mingw32-windres
WINCC ?= x86_64-w64-mingw32-gcc
TRIPLE = x86_64-pc-windows-gnu
.PHONY: linux windows test install
linux:
	cargo build --locked --release
	$(CC) -Os -Wall -s src/linux.c target/release/libtiny_avro.a $$(pkg-config --libs --cflags ibus-1.0) -lm -o target/tiny-avro
windows:
	cargo build --locked --release --target $(TRIPLE)
	$(WINDRES) -I. packaging/windows.rc -O coff -o target/windows.res.o
	$(WINCC) -Os -Wall -s -static -mwindows src/windows.c target/windows.res.o target/$(TRIPLE)/release/libtiny_avro.a -luserenv -lws2_32 -lbcrypt -lntdll -lsynchronization -lgdi32 -lshell32 -o target/tiny-avro.exe
test:
	cargo test --locked
	$(CC) -O2 tests/shortcut.c -o target/shortcut-test
	target/shortcut-test
install:
	install -Dm755 target/tiny-avro $(DESTDIR)/usr/libexec/tiny-avro
	install -Dm644 tiny-avro.xml $(DESTDIR)/usr/share/ibus/component/tiny-avro.xml
	install -Dm644 assets/tiny-avro.svg $(DESTDIR)/usr/share/icons/hicolor/scalable/apps/tiny-avro.svg
	install -Dm644 packaging/tiny-avro.desktop $(DESTDIR)/usr/share/applications/tiny-avro.desktop

.PHONY: uninstall setup icons
uninstall:
	rm -f $(DESTDIR)/usr/libexec/tiny-avro $(DESTDIR)/usr/share/ibus/component/tiny-avro.xml
	rm -f $(DESTDIR)/usr/share/icons/hicolor/scalable/apps/tiny-avro.svg $(DESTDIR)/usr/share/applications/tiny-avro.desktop

setup: windows
	makensis packaging/setup.nsi

icons:
	sh packaging/icons.sh

.PHONY: appimage
appimage: linux
	sh packaging/appimage.sh
