# cuts the real functions out of a source tree: gen.py <tree with the four game files> <out.inc>
import sys,re
t,o=sys.argv[1]+'/SwitchWaker/game/src/',sys.argv[2]
def rd(f):return open(t+f,encoding='utf-8').read()
def fn(s,start):
    i=s.index(start);j=s.index('{',i);d=0
    for k in range(j,len(s)):
        d+=(s[k]=='{')-(s[k]=='}')
        if d==0:return s[i:k+1]
def cut(s,a,b):i=s.index(a);return s[i:s.index(b,i)]
out=[fn(rd('f_op/f_op_actor_mng.cpp'),'bool fopAcM_entrySolidHeap(')]
w=rd('d/d_water_mark.cpp');w=w[w.index('cPhs_State dWaterMark_c::create()'):]
a='#if defined(__3DS__)\n    // J3DMat' if '// J3DMat' in w else '    JKRSolidHeap* heap = mDoExt'
out.append('cPhs_State waterMark(){\n'+cut(w,a,'    mpModel->setBaseScale')+'return cPhs_COMPLEATE_e;}')
w=rd('d/d_wpillar.cpp');w=w[w.index('cPhs_State dWpillar_c::create()'):]
out.append('cPhs_State wpillar(){\n'+cut(w,'    J3DModelData* modelData;\n','    mHeight = mScale.y')+'return cPhs_COMPLEATE_e;}')
w=rd('d/actor/d_a_saku.cpp')
a='#if defined(__3DS__)\n    // J3DMat' if '// J3DMat' in w else '    for (int i = 0; i < 2; i++) {\n        if (field_0xEF8[i] != 0) {\n            m_heap'
w=w[w.index('    setMoveBGMtx();'):]
out.append('cPhs_State saku(){s32 heapSize=0;\n'+cut(w,a,'    CreateInit();')+'return cPhs_COMPLEATE_e;}')
w=rd('d/actor/d_a_himo3.cpp')
i=w.index('0xa220');s=max(w.rfind('#if defined',0,i),w.rfind('            i_this->m0298 = 0;\n        }\n',0,i))
if w[s]!='#':s=w.index('}\n',s)+2
out.append('cPhs_State himo3(){cPhs_State PVar1;\n'+w[s:w.index('        i_this->m15C0 = ',s)]+'return cPhs_COMPLEATE_e;}')
open(o,'w').write('\n'.join(out))
