#!/bin/bash
# each broken variant of the new code must fail
T=$(cd "$(dirname "$0")" && pwd); G=SwitchWaker/game/src
m(){ D=$(mktemp -d); cp -r $T/../b/. $D/; python3 -I - "$D/$G/$2" "$3" "$4" "$5" <<'P'
import sys
f,o,n,k=sys.argv[1:];s=open(f,encoding='utf-8').read();p=-1
for _ in range(int(k)): p=s.index(o,p+1)
open(f,'w',encoding='utf-8').write(s[:p]+n+s[p+len(o):])
P
 [ $? = 0 ] || { echo "MUTANT NOT MADE $1"; exit 1; }
 $T/run.sh $D > $D/out 2>&1; r=$?; [ $r = 1 ] && echo "caught  $1" || echo "MISSED  $1 ($r)"; rm -r $D; }
A=f_op/f_op_actor_mng.cpp
m "actor retry: guard never raised" $A "        g_pcNewMayFail++;
        bool result" "        bool result" 1
m "actor retry: guard left up" $A "        g_pcNewMayFail--;
        if" "        if" 1
m "actor estimate: guard never raised" $A "            g_pcNewMayFail++;" "" 1
for x in "d/d_water_mark.cpp:0x200" "d/d_wpillar.cpp:0x400" "d/actor/d_a_saku.cpp:0x400" "d/actor/d_a_himo3.cpp:0x400"; do f=${x%%:*}; z=${x##*:}
 m "$f: no extra room" $f " + $z" "" 1; m "$f: guard never raised" $f "g_pcNewMayFail++;" "" 1; m "$f: guard left up" $f "g_pcNewMayFail--;" "" 1; done
m "saku second heap: guard never raised" d/actor/d_a_saku.cpp "g_pcNewMayFail++;" "" 2
m "saku second heap: guard left up" d/actor/d_a_saku.cpp "g_pcNewMayFail--;" "" 2
