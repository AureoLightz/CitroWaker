#!/bin/bash
# run.sh <binary> <first> <last> [frames]
export ASAN_OPTIONS=detect_leaks=0
for s in $(seq $2 $3); do echo "$s $(timeout 60 $1 $s ${4:-200} 2>/dev/null || echo CRASH)"; done
