#!/bin/sh
# Reuse the native Mac objects and the existing blank-save Human intro test.
# All writes by the sampling executable stay in a disposable directory.
set -eu
cd "$(dirname "$0")/../.."
rom=$(realpath "${1:?Pass the path to your US ROM}")
build=$(mktemp -d "$PWD/port/build/market.XXXXXX")
trap 'rm -rf "$build"' EXIT
rl=port/third_party/rl_achievements
brew_root=$(brew --prefix)
clang -O2 -I"$brew_root/include" -I"$brew_root/share/wabt/wasm2c" -Iport/build/w2c -Iport/host_mac \
    -I"$rl/include" -I"$rl/third_party/cjson" -I"$rl/third_party/rcheevos/include" \
    -I"$rl/third_party/rcheevos/src" -DRC_DISABLE_LUA -Wno-parentheses-equality \
    -DPSZ_SAMPLE_MARKET port/host_mac/host_mac.c \
    $(find port/build/host_obj -name '*.o' ! -name host_mac.o) $(pkg-config --cflags --libs sdl2) \
    -framework AppKit -framework Foundation -framework Metal -framework UniformTypeIdentifiers \
    -o "$build/sample-market"
for color in 0 1 2 3 4; do
    dir="$build/$color"
    mkdir "$dir"
    (cd "$dir" && PSZ_SAMPLE_MAG="$color" "$build/sample-market" --rom "$rom" \
        --verify charcreate --data "$dir" --save-path "$dir/test.sav" >test.log 2>&1) ||
        { tail "$dir/test.log"; exit 1; }
    test -s "$dir/market.bin"
    cat "$dir/market.bin" >> "$build/market.bin"
done
mv "$build/market.bin" port/build/market.bin
