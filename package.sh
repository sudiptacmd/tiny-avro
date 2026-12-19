#!/bin/sh
# Run after make linux and make setup.
set -eu
version=0.1.1
stage=$(mktemp -d target/package.XXXXXX)
test -f target/tiny-avro-setup-x64.exe
test -f target/tiny-avro.exe
test "$(uname -m)" = x86_64
desktop-file-validate packaging/tiny-avro.desktop
make install DESTDIR="$stage/root"
docs="$stage/root/usr/share/doc/tiny-avro"
mkdir -p "$docs" "$stage/control"
cp -r LICENSE NOTICE.md licenses settings.ini "$docs"
cp LICENSE "$docs/copyright"
cat > "$stage/control/control" <<CONTROL
Package: tiny-avro
Version: $version
Section: utils
Priority: optional
Architecture: amd64
Maintainer: Sudipta Goswami <56980003+sudiptacmd@users.noreply.github.com>
Homepage: https://github.com/sudiptacmd/tiny-avro
Depends: ibus, libibus-1.0-5, libglib2.0-0 (>= 2.70), libc6 (>= 2.34), libgcc-s1
Recommends: fonts-noto-core
Description: Offline Bengali keyboard for IBus
 Includes Avro Phonetic, five fixed layouts, Unicode and Bijoy 2000 output.
CONTROL
printf '2.0\n' > "$stage/debian-binary"
tar --owner=0 --group=0 -C "$stage/control" -czf "$stage/control.tar.gz" .
tar --owner=0 --group=0 -C "$stage/root" -czf "$stage/data.tar.gz" .
(cd "$stage" && ar rcsD "../tiny-avro_${version}_amd64.deb" debian-binary control.tar.gz data.tar.gz)

tar -czf target/tiny-avro-linux-x64.tar.gz --transform='s,^,tiny-avro/,' \
  LICENSE NOTICE.md licenses settings.ini Makefile tiny-avro.xml packaging/tiny-avro.desktop assets/tiny-avro.svg target/tiny-avro
sh packaging/appimage.sh
python3 - <<'PY'
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED
with ZipFile("target/tiny-avro-windows-x64.zip", "w", ZIP_DEFLATED) as z:
    z.write("target/tiny-avro.exe", "tiny-avro.exe")
    for path in ["LICENSE", "NOTICE.md", "settings.ini", *sorted(Path("licenses").glob("*.txt"))]:
        z.write(path)
PY
(cd target && sha256sum tiny-avro-x86_64.AppImage tiny-avro-setup-x64.exe tiny-avro-windows-x64.zip tiny-avro-linux-x64.tar.gz "tiny-avro_${version}_amd64.deb" > SHA256SUMS)
