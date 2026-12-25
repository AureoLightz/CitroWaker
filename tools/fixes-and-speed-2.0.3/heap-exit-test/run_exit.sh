#!/bin/bash
T=$(cd "$(dirname "$0")" && pwd); O=$(mktemp -d); python3 -I $T/exit_gen.py $1 $O/c.inc && g++ -std=gnu++20 -g -w -pthread -fsanitize=address,undefined -DCUT="\"$O/c.inc\"" $T/exit_test.cpp -o $O/t && ASAN_OPTIONS=detect_leaks=0 $O/t; r=$?; rm -r $O; exit $r
