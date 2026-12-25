import sys
s=open(sys.argv[1]+'/n3ds/src/main_3ds.cpp',encoding='utf-8').read()
i=s.index('static bool exitNeedsRestart') if 'static bool exitNeedsRestart' in s else s.index('extern "C" void userAppExit(void){')
j=s.index('// (Claude v82) libctru'); k=s.index('extern "C" void __appExit(void){'); l=s.index('extern "C" [[noreturn]] void __libctru_exit')
open(sys.argv[2],'w').write(s[i:j]+s[k:l])
