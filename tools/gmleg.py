"""Pasa el codigo de un script a texto legible (aproximado, solo para leer): gmleg.py data.win NOMBRE..."""
import sys,re,subprocess,os
AQ=os.path.dirname(os.path.abspath(__file__))
B={'mul':'*','div':'/','add':'+','sub':'-','and':'&','or':'|','xor':'^','rem':'div','mod':'%','shl':'<<','shr':'>>'}; CM={1:'<',2:'<=',3:'==',4:'!=',5:'>=',6:'>'}
ES={-1:'self',-2:'other',-5:'global',-7:'loc',-15:'arg',-16:'static'}
def lee(n):
    t=subprocess.run([sys.executable,'-X','utf8','-I',AQ+'/gmdis.py',sys.argv[1],n,'20000'],capture_output=True,text=True,encoding='utf-8').stdout.splitlines()[1:]
    st=[]; out=[]; sal=set(); L=[]
    for l in t:
        m=re.match(r'\s*([0-9a-f]+) (\w+)\.(\d+)\.(\d+) (-?\d+) ?(.*)',l)
        if m: L.append((int(m[1],16),m[2],int(m[3]),int(m[4]),int(m[5]),m[6])); 
        if m and m[2] in('b','bt','bf'): sal.add(int(m[6].split()[-1],16))
    pop=lambda: st.pop() if st else '?'
    for a,o,t1,t2,lo,x in L:
        if a in sal:
            if st: out.append('   // pila: '+' ; '.join(st))
            out.append(f'{a:x}:')
        v=re.match(r"\(\('([^']*)', (-?\d+), -?\d+\), '(0x[0-9a-f]+)'\)",x)
        if o.startswith('push') and v:
            nm,k=v[1],int(v[3],16)
            if k==0 or k==0x10 or k==0x90: i=pop(); q=pop(); st.append(f'{ES.get(int(q) if re.fullmatch("-?[0-9]+",q) else 0,q)}.{nm}[{i}]')
            elif k==0x80: st.append(f'{pop()}.{nm}')
            else: st.append((ES.get(lo,str(lo))+'.' if lo not in(-7,-15,-6) else '')+nm)
        elif o.startswith('push'): st.append(x if x and x!='0' or t1 not in(15,) else str(lo)) if t1!=15 else st.append(str(lo))
        elif o=='pop' and v:
            nm,k=v[1],int(v[3],16)
            if k in(0,0x10,0x90):
                if t1==2: w=None; i=pop(); q=pop(); w=pop()
                else: i=pop(); q=pop(); w=pop()
                out.append(f'   {ES.get(int(q) if re.fullmatch("-?[0-9]+",q) else 0,q)}.{nm}[{i}] = {w}')
            elif k==0x80:
                if t1==2: w=pop(); q=pop(); w,q=(w,q)
                else: q=pop(); w=pop()
                out.append(f'   ({q}).{nm} = {w}')
            else: out.append(f'   {ES.get(lo,str(lo))+"." if lo not in(-7,) else ""}{nm} = {pop()}')
        elif o in B: r=pop(); l_=pop(); st.append(f'({l_} {B[o]} {r})')
        elif o=='cmp': r=pop(); l_=pop(); st.append(f'({l_} {CM.get((lo>>8)&255,"?")} {r})')
        elif o in('neg','not'): st.append(f'{o}({pop()})')
        elif o=='call': n_=int(x.split()[0]) if 0 else lo; ar=[pop() for _ in range(lo)]; st.append(f'{x.strip()}({", ".join(ar)})')
        elif o=='callv': f=pop(); s_=pop(); ar=[pop() for _ in range(lo)]; st.append(f'{s_}::{f}({", ".join(ar)})')
        elif o=='popz': out.append('   '+pop())
        elif o=='dup': 
            if lo==0 and st: st.append(st[-1])
            elif st: out.append(f'   // dup {lo} t{t1}'); st.extend(st[-2:]) if lo<256 else None
        elif o in('ret','exit'): out.append('   return '+(pop() if o=='ret' else ''))
        elif o in('bt','bf'): out.append(f'   if {"" if o=="bt" else "!"}{pop()} goto {x.split()[-1][2:]}')
        elif o=='b': out.append(f'   {"// pila: "+st[-1]+" -> " if st else ""}goto {x.split()[-1][2:]}')
        elif o in('conv',): pass
        elif o=='break' and lo==-5: pass
        else: out.append(f'   // {o}.{t1}.{t2} {lo} {x}')
    return out
if __name__=='__main__':
    for n in sys.argv[2:]: print('=====',n); print('\n'.join(lee(n)))
