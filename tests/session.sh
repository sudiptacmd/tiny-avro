#!/bin/sh
set -eu
tmp=$(mktemp -d)
export HOME="$tmp" XDG_CONFIG_HOME="$tmp/config" XDG_CACHE_HOME="$tmp/cache" XDG_DATA_HOME="$tmp/data" XDG_RUNTIME_DIR="$tmp" IBUS_ADDRESS="unix:path=$tmp/bus" GSETTINGS_BACKEND=memory GIO_USE_VFS=local
unset DISPLAY WAYLAND_DISPLAY
mkdir -p "$tmp/components"
if [ "${1:-}" = "--custom" ]; then
    mkdir -p "$XDG_CONFIG_HOME/tiny-avro"
    printf '%s\n' 'hotkey=Ctrl+Alt+J' 'output=Bijoy' > "$XDG_CONFIG_HOME/tiny-avro/settings.ini"
fi
export IBUS_COMPONENT_PATH="$tmp/components"
if [ "${1:-}" != "--appimage" ] && [ "${1:-}" != "--mounted" ]; then
    sed "s|/usr/libexec|$PWD/target|" tiny-avro.xml > "$tmp/components/tiny-avro.xml"
fi
ibus-daemon -s -t none --address="$IBUS_ADDRESS" &
pid=$!
trap 'kill "$pid" || true; rm -rf "$tmp"' EXIT
sleep 0.5
if [ "${1:-}" = "--mounted" ]; then
    # Exercise the pinned runtime with fd 3 occupied so the FUSE lifetime
    # pipe cannot be assumed to have any fixed descriptor number.
    TMPDIR="$tmp" target/tiny-avro-x86_64.AppImage 3</dev/null &
    app=$!
    sleep 1
    test "$(ibus engine)" = "tiny-avro"
    cache=$XDG_CACHE_HOME/tiny-avro/appimage
    test "$(readlink "/proc/$app/exe")" = "$cache/tiny-avro"
    cmp "$cache/tiny-avro.png" assets/tiny-avro.png
    test ! -e "/proc/$app/fd/1023"
    if grep -F " $tmp/.mount_" /proc/self/mounts; then
        echo "AppImage mount still active" >&2
        exit 1
    fi
elif [ "${1:-}" = "--appimage" ]; then
    target/tiny-avro-x86_64.AppImage --appimage-extract-and-run &
    sleep 1
    test "$(ibus engine)" = "tiny-avro"
else
    ibus list-engine | grep tiny-avro
fi
python3 tests/input.py "$@"
