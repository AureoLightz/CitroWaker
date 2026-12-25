# gen.py <tree a|b> <out.inc> : the real code of the lane, cut out of renderer3ds.cpp / backend3ds.cpp by its first and last lines
import sys,re
W='/tmp/claude-0/s/151314486842/scratchpad/mega2/renderer/'; v=sys.argv[1]
s=open(W+v+'/hw6/src3ds/renderer3ds.cpp').read(); b=open(W+'t_a/hw6/src3ds/backend3ds.cpp').read()
def cut(t,a,z,inc=True,start=0):
    i=t.index(a,start); j=t.index(z,i+len(a)); return t[i:j+(len(z) if inc else 0)]
o=[]
if '// A joined run (poseRun) that finds' in s: o.append(cut(s,'// A joined run (poseRun) that finds','static uint32_t dynPackGeometry(',False))
o.append(cut(s,'static uint32_t dynPackGeometry(','bool Renderer3ds::dynTry(',False))
o.append(cut(s,'struct PoseShape {','struct PoseScan',False).replace('void Renderer3ds::poseRunDone','void Host::poseRunDone'))
# the rest of poseRun after a run was measured (k draws, need): shape search, build, moves, the joined draw
body=cut(s,'  PoseShape* P = nullptr; PoseShape* old = &g_poseShapes[0];','  return k;\n}')
o.append('size_t Host::poseRunTail(size_t k, uint32_t need) {\n  Ev& x = evs_.front(); GxState& S = x.state(); const auto view = S.uniformView();\n'+body)
# dynTry from the reservation on (N3DS_DYN_RECORD's part before it is off)
t=cut(s,'  const size_t mark = be_.geometryMark();\n  uint8_t* vb','  const size_t vbytes = size_t(P.stride) * geom.v.count;\n')
i=s.index('    g_dynRecStats[2]++;\n  }\n'); u=cut(s,'  if (!','  e->drawnFrame = frames_;',False,i)
u=u.replace('  fogVerify(errLog_, L, P.pica(), S.draw.fog, "dyn");\n','')
o.append('bool Host::dynTail(Ev& use, const GxDraw& geom, DynEntry* e, DrawReport& D) {\n  DrawPacket& P = e->packet;\n'+t+u+'  return true;\n}\n')
c=re.search(r'if\(!prepared && !hit\)(\w+)\(packet_, use\.state\(\), geom, opt, fc',s).group(1)
o.append('#define FULL_BUILD '+c+'\n')
# backend
be=[cut(b,'void* Backend3ds::arenaAlloc(','bool Backend3ds::loadShader(',False),cut(b,'void Backend3ds::flushArena() {','\n}\n')]
be.append('bool Backend3ds::draw(C3dPlan& L) {\n'+cut(b,'  auto inArena=[this]','std::memcpy(ib,L.indices,size_t(L.indexCount)*2);}\n')+'  queue(L, vb, ib, direct); return true;\n}\n')
open(sys.argv[2],'w').write('\n'.join(o)); open(sys.argv[2]+'.be','w').write('\n'.join(be))
