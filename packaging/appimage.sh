#!/bin/sh
# Use the pinned x86-64 AppImage type 2 runtime and the system IBus stack.
set -eu
runtime=target/runtime-x86_64
if [ ! -f "$runtime" ]; then
  curl -fLSs https://github.com/AppImage/type2-runtime/releases/download/continuous/runtime-x86_64 -o "$runtime"
fi
echo "617aa77314d57c8b8e4fae9c3f0b35af7b30d5529cb69e98f64f92510ed98a46  $runtime" | sha256sum -c -
stage=$(mktemp -d target/appimage.XXXXXX)
dir=$stage/AppDir
install -Dm755 target/tiny-avro "$dir/usr/libexec/tiny-avro"
install -m755 packaging/AppRun "$dir/AppRun"
cp assets/tiny-avro.png "$dir/"
ln -s tiny-avro.png "$dir/.DirIcon"
sed -e 's/^Exec=.*/Exec=tiny-avro/' -e '/^TryExec=/d' packaging/tiny-avro.desktop > "$dir/tiny-avro.desktop"
desktop-file-validate "$dir/tiny-avro.desktop"
mkdir -p "$dir/usr/share/doc/tiny-avro"
cp -r LICENSE licenses NOTICE.md settings.ini "$dir/usr/share/doc/tiny-avro/"
offset=$(wc -c < "$runtime")
mksquashfs "$dir" "$stage/image" -offset "$offset" -comp zstd -noappend -all-root -no-progress -processors 2
dd if="$runtime" of="$stage/image" conv=notrunc status=none
chmod 755 "$stage/image"
mv "$stage/image" target/tiny-avro-x86_64.AppImage
