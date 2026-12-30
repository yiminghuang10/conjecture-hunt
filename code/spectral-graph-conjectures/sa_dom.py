import numpy as np, sys
rng=np.random.default_rng(int(sys.argv[1]))
def sc(B):
    n=len(B)+1; A=np.zeros((n,n)); A[1:,1:]=B; A[0,1:]=A[1:,0]=1
    e=np.linalg.eigvalsh(A); return e[-1]-e[-2]
best=9
for run in range(400):
    m=int(rng.integers(5,35)); p=rng.uniform(0.05,0.9)
    B=np.triu((rng.random((m,m))<p).astype(float),1); B=B+B.T
    s=sc(B); T=0.05
    for it in range(3000):
        i,j=rng.integers(0,m,2)
        if i==j: continue
        B[i,j]=B[j,i]=1-B[i,j]; s2=sc(B)
        if s2<s or rng.random()<np.exp((s-s2)/T): s=s2
        else: B[i,j]=B[j,i]=1-B[i,j]
        T*=0.998
    if s<best:
        best=s; np.save('dom_%s.npy'%sys.argv[1],B); print(run,m,s,B.sum(1).astype(int).tolist(),flush=True)
