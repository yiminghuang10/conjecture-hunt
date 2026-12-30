from sympy import factorint, isprime
from math import gcd
n=4782975
print('n factor',factorint(n),' 3^14 =',3**14)
for m in range(n-6,n+1): print(m, factorint(m))
P=max(m for m in range(2,n+1) if len(factorint(m))==1 and m>n-10)
p=list(factorint(P))[0]; b=n-P; print('P',P,'p',p,'b',b)
def leg(N,q):
    s=0; t=q
    while t<=N: s+=N//t; t*=q
    return s
LN=leg(n,3); mn=None; cnt=0; arg=None
for k in range(b+1,n-b):
    if gcd(k,n)!=1: continue
    cnt+=1
    v=LN-leg(k,3)-leg(n-k,3)
    if mn is None or v<mn: mn=v; arg=k
print('coprime k in band:',cnt,' min v_3(C(n,k)) =',mn,'attained at k =',arg)
