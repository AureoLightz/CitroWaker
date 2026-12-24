"""Test B: divide the counts of sound / loading functions by 64 in the text form of n3ds/pgo/ww.profdata.
llvm-profdata merge -text ww.profdata -o a.txt; python3 reweight_profile.py a.txt b.txt; llvm-profdata merge b.txt -o ww.profdata"""
import re, sys
aud = re.compile(r'DSP|JASystem|JAudio|JAI|ZeldaAudio|audio|AUDIO|Audio|AI\.cpp|StepLocked|Sha16|Decompress|JKRDvd|imixcopy|mDoAud|ARAM')
L = open(sys.argv[1]).read().split('\n'); i = 0
while i < len(L):
    if L[i].startswith('# Func Hash:'):
        k = int(L[i + 3])
        if aud.search(L[i - 1]):
            for j in range(i + 5, i + 5 + k): L[j] = str((int(L[j]) + 63) // 64)
        i += 5 + k
    else: i += 1
open(sys.argv[2], 'w').write('\n'.join(L))
