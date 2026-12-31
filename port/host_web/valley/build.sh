#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
out=../../web/valley
mkdir -p "$out"
cc=${CC:-clang}
if [[ -z "${CC:-}" ]] && command -v brew >/dev/null; then
  llvm="$(brew --prefix llvm)/bin/clang"
  if [[ -x "$llvm" ]]; then cc="$llvm"; fi
fi
"$cc" --target=wasm32 -O3 -nostdlib -fno-builtin -Wl,--no-entry -Wl,--export-all field.c -o "$out/field.wasm"
cp index.html *.js "$out/"
cp "${THREE_DIR:-node_modules/three}"/{build/three.module.min.js,LICENSE} "$out/"

examples="${THREE_DIR:-node_modules/three}/examples/jsm"
for file in loaders/GLTFLoader utils/BufferGeometryUtils utils/SkeletonUtils; do
  sed -e "s|from 'three'|from './three.module.min.js'|" -e "s|../utils/BufferGeometryUtils.js|./BufferGeometryUtils.js|" "$examples/$file.js" > "$out/${file##*/}.js"
done

# Preserve the generated ROM launcher and its relative WASM URL on local builds.
if [[ -f "$out/../index.html" ]] && ! cmp -s ../landing.html "$out/../index.html"; then
  if grep -q 'psz_web.wasm' "$out/../index.html"; then
    cp "$out/../index.html" "$out/../launcher.html"
  fi
fi
if [[ -f "$out/../launcher.html" ]]; then
  # A fresh build may not have the local Lake Bend captures.
  cover=preview.jpg
  [[ ! -f "$out/lake-bend.jpg" ]] || cover=lake-bend.jpg
  # Drop unavailable links entirely so a build without recordings stays usable.
  optional_link() {
    if [[ -s "$out/$2" ]]; then
      printf '/id="%s"/s/ hidden//' "$1"
    else
      printf '/id="%s"/d' "$1"
    fi
  }
  films=''
  for name in lake-bend pass relay vault; do
    if [[ -s "$out/$name.jpg" && -s "$out/$name.mp4" ]]; then
      films="$films $name"
    fi
  done
  sed -e "$(optional_link watch-overview overview.mp4)" \
      -e "$(optional_link watch-makara-A makara-A.mp4)" \
      -e "$(optional_link watch-makara-B makara-B.mp4)" \
      -e "$(optional_link watch-shrine-A shrine-A.mp4)" \
      -e "$(optional_link watch-shrine-B shrine-B.mp4)" \
      -e "$(optional_link watch-overviewB overviewB.mp4)" \
      -e "$(optional_link watch-native-A native-A.mp4)" \
      -e "$(optional_link watch-native-B native-B.mp4)" \
      -e "$(optional_link watch-combat combat.mp4)" \
      -e "$(optional_link watch-return return.mp4)" -e "s/LOCAL_FILMS/$films/" -e "s/lake-bend.jpg/$cover/g" \
      -e "$(optional_link walkthrough lake-bend.mp4)" \
      -e "$(optional_link crossings lake-crossings.jpg)" \
      ../landing.html > "$out/../index.html"
fi
