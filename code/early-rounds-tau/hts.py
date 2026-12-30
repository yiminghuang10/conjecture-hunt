import random,sys
from ht import per
def val(p,n): return per(p[1:],p[0],n)
def search(n,sign,iters=30,seed=0):
    rnd=random.Random(seed)
    conj = list(range(n+1,0,-1)) if sign>0 else list(range(1,n+2))  # p[0]=s
    cv=sign*val(conj,n)
    best=None
    for it in range(iters):
        p=list(range(1,n+2)); rnd.shuffle(p)
        v=sign*val(p,n)
        improved=True
        while improved:
            improved=False
            for i in range(n+1):
                for j in range(i+1,n+1):
                    p[i],p[j]=p[j],p[i]
                    w=sign*val(p,n)
                    if w>v: v=w;improved=True
                    else: p[i],p[j]=p[j],p[i]
        if best is None or v>best[0]: best=(v,p[:])
    return best[0]-cv, best[1]
for n in range(7,41,3):
    dmax,pm=search(n,1,10,n); dmin,pn=search(n,-1,10,n)
    print(n,'max diff',dmax, pm[:6], ' min diff',dmin, pn[:6],flush=True)
