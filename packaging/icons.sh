#!/bin/sh
set -eu
mkdir -p target/icons
for icon in tiny-avro english; do
  set --
  for size in 16 24 32 48 128 256; do
    png="target/icons/$icon-$size.png"
    rsvg-convert -w "$size" -h "$size" "assets/$icon.svg" -o "$png"
    set -- "$@" "$png"
  done
  python3 packaging/ico.py "assets/$icon.ico" "$@"
done
cp target/icons/tiny-avro-128.png assets/tiny-avro.png
