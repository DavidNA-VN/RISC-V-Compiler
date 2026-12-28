"""Build both variants, check results and generate a reproducible CSV."""
from pathlib import Path
from subprocess import run
import csv
import re
import tempfile
from sim import simulate

root = Path('tests')
rows = []
for src in sorted(root.glob('*.kpl')):
    name = src.stem
    inp = root/'input'/f'{name}.txt'
    data = inp.read_bytes() if inp.exists() else b''
    expected = b'4\n5\n0' if name=='example4' else (root/'golden'/f'{name}.txt').read_bytes()
    row = [name]
    for level in ['O0','O1']:
        path = Path('demo')/level/f'{name}.asm'
        path.parent.mkdir(exist_ok=True,parents=True)
        p=run(['./kplc',src,path,'-'+level,'-dump'],capture_output=True,check=True)
        assert p.stdout==path.read_bytes()
        asm=path.read_text()
        ops=re.findall(r'^  (\w+)',asm,re.M)
        result,count=simulate(asm,data)
        assert result==expected,(src,level,result,expected)
        row.extend([len(ops),ops.count('lw')+ops.count('sw'),count])
    rows.append(row)
    print(*row)
bad=list((root/'invalid').glob('*.kpl'))
with tempfile.TemporaryDirectory() as tmp:
    for src in bad:
        for level in ['-O0','-O1']:
            path=Path(tmp)/'bad.asm'
            p=run(['./kplc',src,path,level],capture_output=True)
            assert p.returncode==1 and not path.exists() and b':' in p.stdout
rows.append(['TOTAL',*map(sum,zip(*(r[1:] for r in rows)))])
print(*rows[-1])
print(len(rows)-1,'programs passed,',len(bad),'invalid rejected in both modes')
with open('benchmark.csv','w',newline='') as f:
    w=csv.writer(f)
    w.writerow(['program','V2_ops','V2_lw_sw','V2_steps','V3_ops','V3_lw_sw','V3_steps'])
    w.writerows(rows)
