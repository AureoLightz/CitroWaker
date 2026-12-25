v=$1; python3 /tmp/fe.py /tmp /arm/pgo/ww.profdata > /tmp/all
run(){ l="$1"; s=$(echo "$l" | grep -oE -- '-c \S+' | cut -c4-); n=$(echo $s | tr '/' '_'); grep -qx "$s" /c/units || exit 0
g=$(echo "$l" | sed -E 's/-fprofile-use=\S+/-fprofile-generate -mllvm -disable-vp=true/; s/ -o \S+/ -o \/dev\/null/')
eval "$g -mllvm -print-after=pgo-instr-gen" 2>/o/$n.$v.ll; }
export -f run; export v; xargs -P4 -d '\n' -I{} -a /tmp/all bash -c 'run "$1"' _ {}
