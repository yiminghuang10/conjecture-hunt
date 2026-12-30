from math import comb,factorial
from functools import lru_cache
import sys
N=int(sys.argv[1])
@lru_cache(None)
def lah(i,k):
    if k==0: return 1 if i==0 else 0
    return comb(i-1,k-1)*factorial(i)//factorial(k)
@lru_cache(None)
def S2(n,k):
    if n==k: return 1
    if k==0 or k>n: return 0
    return k*S2(n-1,k)+S2(n-1,k-1)
def polymul(a,b):
    r=[0]*(len(a)+len(b)-1)
    for i,x in enumerate(a):
        if x:
            for j,y in enumerate(b): r[i+j]+=x*y
    return r
def tau_from_a(a):
    n=len(a)-1
    return [sum((-1)**(n-i)*a[i]*lah(i,k) for i in range(k,n+1)) for k in range(n+1)]
def check(c):
    cc=c[1:]; m=len(cc); k=0
    while k<m-1 and cc[k+1]>=cc[k]: k+=1
    while k<m-1 and cc[k+1]<=cc[k]: k+=1
    lc=min((cc[j]**2/(cc[j-1]*cc[j+1]) for j in range(1,m-1)),default=9)
    return k==m-1, lc
def parts(n,mx=None):
    if mx is None: mx=n
    if n==0: yield []; return
    for p in range(min(n,mx),0,-1):
        for r in parts(n-p,p): yield [p]+r
# falling-factorial expansion of a polynomial given by values: use a_k = Delta^k Q(0)/k!; c_k for unions directly from Q values
def c_from_Q(Qvals,n):
    d=Qvals[:]; c=[]
    for k in range(n+1):
        c.append(d[0]//factorial(k)); d=[d[i+1]-d[i] for i in range(len(d)-1)]
    return c
worst_u=(9,None); worst_m=(9,None); bad=[]
for n in range(3,N+1):
    for P in parts(n):
        # union of cliques: Q(y)=prod rising(y,a)
        Qv=[]
        for y in range(n+1):
            v=1
            for a in P:
                for t in range(a): v*=(y+t)
            Qv.append(v)
        c=c_from_Q(Qv,n); u,lc=check(c)
        if not u: bad.append(('union',P))
        if lc<worst_u[0]: worst_u=(lc,P)
        # complete multipartite: sigma = prod Touchard
        s=[1]
        for a in P: s=polymul(s,[S2(a,i) for i in range(a+1)])
        c=tau_from_a(s); u,lc=check(c)
        if not u: bad.append(('multipartite',P))
        if lc<worst_m[0]: worst_m=(lc,P)
    print(n,'bad',len(bad),'worst LC union %.4f'%worst_u[0],worst_u[1][:8],'multipartite %.4f'%worst_m[0],worst_m[1][:8],flush=True)
print(bad[:20])
