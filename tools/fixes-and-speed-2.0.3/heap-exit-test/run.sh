#!/bin/bash
# run.sh <source tree>  (old: a, new: b)
T=$(cd "$(dirname "$0")" && pwd); O=$(mktemp -d); python3 -I $T/gen.py "$1" $O/cut.inc || exit 9
g++ -std=gnu++20 -g -O1 -fcheck-new -fsanitize=address,undefined -fno-sanitize-recover=undefined -fpermissive -w -D__3DS__ -I$T/stub -DCUT="\"$O/cut.inc\"" $T/heap_test.cpp $T/../../src/SwitchWaker/native/src/pc/game_hooks/pc_jkr_heap.cpp -o $O/t || exit 8
ASAN_OPTIONS=detect_leaks=0:handle_abort=0:handle_sigill=0:alloc_dealloc_mismatch=0 $O/t; r=$?; rm -r $O; exit $r
