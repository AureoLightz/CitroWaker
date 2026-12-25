#!/usr/bin/env python3
"""make_tree.py <USA source tree> <European tree> <SwitchWaker checkout> <generated GZLP01 headers>
Brings the European source tree up to date with the USA one. Only files whose bytes changed are written, so a second run builds only those."""
import os, shutil, sys
from pathlib import Path
T, P, U, H = map(Path, sys.argv[1:5]); here = Path(__file__).resolve().parent
KEEP = ('n3ds/public-build', 'n3ds/gen', 'n3ds/build.log', 'SwitchWaker/build/assets', 'SwitchWaker/build/native-linux/compile_commands.json', 'SwitchWaker/game/src/pal', 'n3ds/src/region_build_3ds.h')
changed = 0
def put(dst, data, mode=None):
    global changed
    if dst.is_file() and not dst.is_symlink() and dst.stat().st_size == len(data) and dst.read_bytes() == data: return
    dst.parent.mkdir(parents=True, exist_ok=True); dst.write_bytes(data); changed += 1
    if mode is not None: dst.chmod(mode)
def sync(src, dst, skip=(), delete=True):
    seen = set()
    for r, ds, fs in os.walk(src):
        rel = os.path.relpath(r, src); rel = '' if rel == '.' else rel + '/'
        ds[:] = [d for d in ds if rel + d not in skip]
        (dst / rel).mkdir(parents=True, exist_ok=True)   # empty folders too: include paths run through some of them
        for d in list(ds):
            if (Path(r) / d).is_symlink(): fs.append(d); ds.remove(d)
        for f in fs:
            n = rel + f
            if n in skip: continue
            seen.add(n); s, d = Path(r) / f, dst / n
            if s.is_symlink():
                if not (d.is_symlink() and os.readlink(d) == os.readlink(s)):
                    d.parent.mkdir(parents=True, exist_ok=True)
                    if d.is_symlink() or d.exists(): d.unlink()
                    os.symlink(os.readlink(s), d)
            else: put(d, s.read_bytes(), s.stat().st_mode & 0o777)
    if delete:
        for r, ds, fs in os.walk(dst):
            rel = os.path.relpath(r, dst); rel = '' if rel == '.' else rel + '/'
            ds[:] = [d for d in ds if rel + d not in skip]
            for f in fs:
                if rel + f not in seen and rel + f not in skip: (Path(r) / f).unlink()
sync(T, P, KEEP)
pal = T / 'SwitchWaker/game/src/pal'
sync(pal if pal.is_dir() else U / 'game/src/pal', P / 'SwitchWaker/game/src/pal')
A = P / 'SwitchWaker/build/assets/GZLP01'; table = 'include/assets/cos_asset_table.inc'
sync(H, A, (table,))
put(A / table, (H / table).read_bytes() + (here / 'extra_rows.inc').read_bytes())
cc = 'SwitchWaker/build/native-linux/compile_commands.json'
put(P / cc, (T / cc).read_bytes().replace(b'-DVERSION=2', b'-DVERSION=3').replace(b'GZLE01', b'GZLP01'))
put(P / 'n3ds/src/region_build_3ds.h', b'#define N3DS_EUR 1\n')
print(changed, 'files written')
