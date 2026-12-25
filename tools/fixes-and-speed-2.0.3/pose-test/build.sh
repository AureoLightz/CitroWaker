#!/bin/bash
# build.sh <tree> <out>
cd /tmp/claude-0/s/151314486842/scratchpad/mega2/renderer/test; python3 gen.py $1 $2.inc || exit 1
g++ -std=gnu++20 -O1 -g -w -ffp-contract=off -fsanitize=address,undefined -fno-sanitize=alignment -DT2P_TEST_SHARED_UNIFORMS -DINC="\"$2.inc\"" -DINCBE="\"$2.inc.be\"" -I. -I../$1/hw6/src -I../$1/hw6/src3ds -I../t_a/hw6/src -I../t_a/hw6/src3ds host.cpp -o $2 2>&1 | grep -E 'error|undefined' | head -${N:-12}
