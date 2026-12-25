#!/bin/bash
# bash run.sh <old tree> <new tree>
set -u; T=$(cd "$(dirname "$0")"; pwd); O=$(realpath $1); N=$(realpath $2); W=$(mktemp -d); cd $W
CXX="g++ -std=c++20 -Wall -Wextra -Wno-unused -Wno-address -g -fsanitize=address,undefined -fno-sanitize-recover=undefined"
H=$N/n3ds/src
$CXX -I$H $T/start_mark_test.cpp -o m && ./m || exit 1
g++ -std=c++20 -g -fsanitize=thread -I$H $T/start_mark_test.cpp -o mt 2>/dev/null && ./mt
for v in $O $N; do python3 -I $T/extract.py $v $W/gen.inc; $CXX -I$H -DGEN='"gen.inc"' -I$W $T/real_test.cpp -o r && ./r; echo "$v exit $?"; done
echo "-- broken variants (each must fail)"
mut() { mkdir -p x; sed "$2" $H/start_mark_3ds.h > x/start_mark_3ds.h; cmp -s x/start_mark_3ds.h $H/start_mark_3ds.h && { echo "NOT CHANGED: $1"; return; }
  $CXX -Ix $T/start_mark_test.cpp -o x/m 2>/dev/null || { echo "DOES NOT COMPILE: $1"; return; }; timeout 60 ./x/m >/dev/null 2>&1 && echo "MISSED: $1" || echo "caught: $1"; }
mut "restart forgets the earlier failure" 's/ == Armed \&\& !earlier) files/ == Armed) files/'
mut "restart counts as failure" 's/ == Armed \&\& !earlier) files.remove();/ == Armed) {}/'
mut "clean exit keeps the mark" 's/ \&\& !bad.load(std::memory_order_acquire)) files.remove();/ \&\& false) files.remove();/'
mut "fatal exit clears the mark" 's/ \&\& !bad.load(std::memory_order_acquire)) files/) files/'
mut "never came: no mark" 's/if (!files.exists()) files.create();//'
mut "never came, closed: cleared" '/void restartFailed/,/^  }/s/bad.store(true, std::memory_order_release);//'
mut "pictures counted from frame 0" 's/from = frames;/from = 0;/'
mut "logos count as pictures" "s/scene\[0\] == 'n'/scene[0] == 'x'/"
mut "found mark not cleared" 's/if (earlier || files.create())/if (!earlier \&\& files.create())/'
mut "pictures keep the mark" '/bool pictures/,/^  }/s/files.remove();//'
mut "no exchange (race)" '/void closing/,/^  }/s/state.exchange(Idle, std::memory_order_acq_rel)/state.load()/'
mutr() { rm -rf y; mkdir -p y/n3ds; cp -r $N/n3ds/src y/n3ds/; sed -i "$2" y/n3ds/src/gpu_3ds.cpp; cmp -s y/n3ds/src/gpu_3ds.cpp $N/n3ds/src/gpu_3ds.cpp && { echo "NOT CHANGED: $1"; return; }
  python3 -I $T/extract.py $W/y $W/gen.inc; $CXX -I$H -DGEN='"gen.inc"' -I$W $T/real_test.cpp -o r2 2>/dev/null || { echo "DOES NOT COMPILE: $1"; return; }; ./r2 >/dev/null 2>&1 && echo "MISSED: $1" || echo "caught: $1"; }
mutr "no commit per line" 's/ if (commit) fsync(fileno(g_log));//'
mutr "lines buffered before the first frame" 's/g_logAsync \&\& !commit \&\& /g_logAsync \&\& /'
mutr "Settings shows On" 's/return g_n3dsLogOn \&\& !g_startLog ? 1 : 0;/return g_n3dsLogOn ? 1 : 0;/'
mutr "saving Settings ends the log" 's/if (g_startLog) { if (on) g_startLog = false; return; }//'
mutr "fatal line forgotten" 's/^    g_start.failed();//'
rm -rf $W
