"""Run from the project root. Python 3.9+ and RARS 1.6."""
import argparse
import concurrent.futures
from pathlib import Path
import subprocess as sp
import tempfile

cli = argparse.ArgumentParser()
cli.add_argument('jar', type=Path)
cli.add_argument('--vm', type=Path, help='directory containing original kplc and kplrun')
cfg = cli.parse_args()
here = Path(__file__).resolve().parent
def run(*args, data=b''):
    return sp.run(args, input=data, capture_output=True, timeout=20, check=True)
def check(src):
    name = src.stem
    data = (here/'input'/(name+'.txt')).read_bytes() if (here/'input'/(name+'.txt')).exists() else b''
    with tempfile.TemporaryDirectory() as d:
        asm, bytecode = Path(d)/'run.asm', Path(d)/'vm.bin'
        dump = run('./kplc', src, asm, '-dump').stdout
        assert dump == asm.read_bytes()
        r = run('java','-jar',cfg.jar,'nc','me','ae2','se3','1000000',asm,data=data)
        if b'Program terminated by calling exit' not in r.stderr:
            raise RuntimeError((src,r.stderr))
        expected = None if name == 'example4' else (here/'golden'/(name+'.txt')).read_bytes()
        if name != 'example4' and r.stdout != expected:
            raise RuntimeError((name,'RARS',r.stdout,'expected',expected))
        if cfg.vm:
            run(cfg.vm/'kplc',src,bytecode)
            v = run(cfg.vm/'kplrun',bytecode,data=data).stdout
            prompt = b'\nPress any key to exit...'
            if prompt not in v:
                raise RuntimeError((name,'VM did not exit',v))
            v = v.replace(prompt,b'',1)
            if name == 'example4':
                print(f'KNOWN {name}: VM={v!r}, RARS={r.stdout!r} (SUM has no assignment)')
                if v.splitlines()[:2]!=[b'4',b'5'] or r.stdout!=b'4\n5\n0':
                    raise RuntimeError('unexpected example4 output')
                return
            if v != r.stdout:
                raise RuntimeError((name,'VM',v,'RARS',r.stdout))
        elif name=='example4':
            assert r.stdout==b'4\n5\n0'
            print('KNOWN example4: SUM has no assignment. See sumfixed.')
            return
        print('PASS',name,repr(r.stdout))
def valid(src):
    try:
        check(src)
    except sp.CalledProcessError as e:
        print(src,e.stdout,e.stderr)
        raise
sources=sorted(here.glob('*.kpl'))
with concurrent.futures.ThreadPoolExecutor(max_workers=4) as pool:
    list(pool.map(valid,sources))
bad=sorted((here/'invalid').glob('*.kpl'))
for src in bad:
    with tempfile.TemporaryDirectory() as d:
        asm=Path(d)/'bad.asm'
        p=sp.run(['./kplc',src,asm],capture_output=True)
        if p.returncode!=1 or asm.exists() or b':' not in p.stdout:
            raise RuntimeError((src,p))
        print('REJECT',src.name,p.stdout.decode().strip())
print(len(sources)-1,'passed, 1 known undefined result,',len(bad),'invalid sources rejected')
