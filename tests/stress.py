"""Differential tests with deterministic seeds. No tools beyond make + Python."""
import random
import subprocess
import tempfile
from pathlib import Path
from sim import simulate

def check(src,inputs):
    path=tmp/'stress.kpl'
    path.write_text(src)
    programs=[]
    for mode in ['-O0','-O1']:
        asm=tmp/'out.asm'
        subprocess.run(['./kplc',path,asm,mode],check=True)
        programs.append(asm.read_text())
    for data in inputs:
        results=[simulate(a,data)[0] for a in programs]
        if results[0]!=results[1]:
            raise AssertionError((src,data,results,programs))

with tempfile.TemporaryDirectory() as folder:
    tmp=Path(folder)
    for seed in range(100):
        rng=random.Random(seed)
        names=['x'+str(i) for i in range(15)]
        def expr(depth):
            if not depth or rng.randrange(4)==0:
                return rng.choice(names+['0','1','2','8','2049'])
            return '('+expr(depth-1)+rng.choice(['+','-','*'])+expr(depth-1)+')'
        def assignment():
            return rng.choice(names)+' := '+expr(3)
        lines=['PROGRAM Stress; VAR pad:ARRAY(.600.) OF INTEGER;']
        lines.extend(x+':INTEGER;' for x in names)
        lines.extend(['i: INTEGER; BEGIN','x0 := READI;'])
        lines.extend(x+' := x0 + '+str(j)+';' for j,x in enumerate(names[1:]))
        lines.append('FOR i := 1 TO 4 DO BEGIN')
        for _ in range(12):
            if rng.randrange(3)==0:
                lines.append('IF '+expr(2)+' <= '+expr(1)+' THEN '+assignment()+' ELSE '+assignment()+';')
            else:
                lines.append(assignment()+';')
        lines.append('END;')
        lines.extend('CALL WRITEI('+x+'); CALL WRITELN;' for x in names)
        lines.append('END.')
        check('\n'.join(lines),[b'-5',b'0',b'11'])
print('PASS 100 generated programs x 3 inputs')
