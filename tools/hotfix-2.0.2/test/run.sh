#!/bin/bash
# usage: run.sh <CitroWaker source tree, patched or not>; exits 1 if sound died in any run. Needs clang++ or g++ (C++20).
set -euo pipefail
src=$(realpath "$1")/SwitchWaker/game/src/JSystem/JAudio; here=$(dirname "$(realpath "$0")"); t=$(mktemp -d); trap 'rm -rf "$t"' EXIT
cp "$src/JASAudioThread.cpp" "$src/JASDSPBuf.cpp" "$here/main.cpp" "$t"; mkdir "$t/inc"; cp "$here/stub_all.h" "$t/inc"
grep -ho '#include "[^"]*"' "$t"/JAS*.cpp | cut -d'"' -f2 | sort -u | while read -r h; do mkdir -p "$t/inc/$(dirname "$h")"; echo '#include "stub_all.h"' > "$t/inc/$h"; done
cxx=$(command -v clang++ || command -v g++)
"$cxx" -std=gnu++20 -O1 -w -DTARGET_PC=1 -D__3DS__ -DVERSION=2 -DVERSION_DEMO=0 -include cstdlib -I"$t/inc" "$t"/*.cpp -lpthread -o "$t/t"
bad=0
for c in "1 150" "400 150" "400 0" "2000 150"; do set -- $c
  for r in 1 2 3; do for sub in 7 6 5 4 3 2 1; do "$t/t" "$1" $sub "$2" & done; done > "$t/out"; wait
  dead=$(grep -c DEAD "$t/out" || true); ok=$(grep -cx ok "$t/out" || true)
  echo "stall $1 ms, sleep $2 us: sound dead in $dead, ok in $ok of 21"; [ "$ok" = 21 ] || bad=1
done
exit $bad
