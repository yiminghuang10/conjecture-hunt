import sys
from math import gcd
from sympy import factorint, isprime
def sq(x,q):
    s=0
    while x: s+=x%q; x//=q
    return s
def lpp(n):
    m=n
    while True:
        f=factorint(m)
        if len(f)==1: return m,list(f)[0]
        m-=1
for r in range(6,61,6):
    n=2**r+2; P,p=lpp(n); b=n-P; f=factorint(n)
    res={}
    for q,e in f.items():
        if q==2: continue
        sn=sq(n,q); best=None
        # scan k from b+1 upward, coprime; stop at lower bound e
        k=b+1; steps=0
        while k<n-b and steps<2000000:
            if gcd(k,n)==1:
                v=(sq(k,q)+sq(n-k,q)-sn)//(q-1)
                if best is None or v<best: best=v
                if best<=e: break
            k+=1; steps+=1
        res[q]=(e,best)
    # small extra primes
    extra=[]
    for q in [x for x in range(3,200) if isprime(x) and n%x]:
        sn=sq(n,q); k=b+1; ok=False; steps=0
        while k<n-b and steps<200000:
            if gcd(k,n)==1 and sq(k,q)+sq(n-k,q)==sn: ok=True;break
            k+=1; steps+=1
        if not ok: extra.append(q)
    print(r,'p=',p,'b=',b,'factors',dict(f),'odd prime (v_n,min v)',res,'extra',extra,flush=True)
