"""Small source-level interpreter for kplc's ASM subset, not a RARS counter."""
import re

def signed(x):
    return (x + 2**31) % 2**32 - 2**31

def simulate(asm, data=b''):
    code, labels, memory = [], {}, {}
    r = dict(sp=0x7fffeffc, zero=0, s0=0)
    addr = dict(look=4096, input_byte=4100, div_text=4112)
    memory[4096] = -1
    output = bytearray()
    for line in asm.splitlines():
        line = line.partition('#')[0].strip()
        if not line or line.startswith('.'):
            continue
        if ':' in line:
            label, _, rest = line.partition(':')
            assert label not in labels
            labels[label] = len(code)
            if label == 'div_text':
                import ast
                msg = ast.literal_eval(rest.split('.asciz')[1].strip()).encode()
            continue
        code.append(re.findall(r'[\w-]+', line))
    pc = 0
    for steps in range(1, 1000001):
        op, *a = code[pc]
        pc += 1
        if op == 'ecall':
            service = r['a7']
            if service == 10:
                return bytes(output), steps
            if service == 1:
                output.extend(str(r['a0']).encode())
            elif service == 11:
                output.append(r['a0'] & 255)
            elif service == 63:
                assert (r['a0'],r['a2']) == (0,1)
                r['a0'] = int(bool(data))
                if data:
                    memory[r['a1']], data = data[0], data[1:]
            elif service == 4:
                assert r['a0'] == addr['div_text']
                output.extend(msg)
            else:
                raise ValueError(service)
            continue
        if op in ('j','jal','ret','jr'):
            if op == 'jal':
                r[a[0]] = pc
            pc = r['ra'] if op=='ret' else r[a[0]] if op=='jr' else labels[a[-1]]
            continue
        d = a[0]
        if op.startswith('b'):
            x,y = r[d],r[a[1]]
            if dict(beq=x==y,bne=x!=y,blt=x<y,bge=x>=y,
                    bgeu=x%2**32>=y%2**32)[op]:
                pc = labels[a[2]]
            continue
        if op in ('lw','sw','lbu'):
            ptr = r[a[2]]+int(a[1])
            assert op=='lbu' or ptr%4==0
            if op=='sw':
                memory[ptr]=r[d]
            else:
                r[d]=memory[ptr]
            continue
        if op=='li':
            v=int(a[1])
        elif op=='la':
            v=addr[a[1]]
        else:
            x=r[a[1]]
            y=0 if len(a)<3 else int(a[2]) if op in ('addi','andi','slli','sltiu') else r[a[2]]
            if op=='div':
                v=(abs(x)//abs(y)) * (-1 if (x<0)!=(y<0) else 1)
            elif op=='slli':
                v=x<<y
            else:
                v=dict(add=x+y,addi=x+y,sub=x-y,mul=x*y,neg=-x,mv=x,
                       andi=x&y,sltiu=int(x%2**32<y%2**32))[op]
        r[d]=signed(v)
    raise RuntimeError('step limit')
