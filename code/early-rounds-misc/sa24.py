import numpy as np, sys, random
rng=np.random.default_rng(int(sys.argv[1])); random.seed(int(sys.argv[1]))
def score(A):
    d=A.sum(1)
    # connectivity check via Laplacian second smallest
    L=np.diag(d)-A
    mu=np.linalg.eigvalsh(L)
    if mu[1]<1e-9: return 1e9,0,0
    la=np.linalg.eigvalsh(A)
    l2=la[-2]; m2=mu[-2]
    return 2**np.sqrt(m2)-l2, l2, m2
def seed(n):
    t=rng.integers(0,4)
    A=np.zeros((n,n))
    if t==0:
        a=rng.integers(8,13); b=n-a
        A[:a,:a]=1; A[a:,a:]=1
        np.fill_diagonal(A,0); A[a-1,a]=A[a,a-1]=1
    else:
        p=rng.uniform(0.3,0.9); M=(rng.random((n,n))<p).astype(float); A=np.triu(M,1); A=A+A.T
    return A
best_all=1e9
for run in range(1000):
    n=int(rng.integers(16,30)); A=seed(n); s=score(A)[0]; T=0.05
    for it in range(4000):
        i,j=rng.integers(0,n,2)
        if i==j: continue
        A[i,j]=A[j,i]=1-A[i,j]
        s2=score(A)[0]
        if s2<s or rng.random()<np.exp((s-s2)/T): s=s2
        else: A[i,j]=A[j,i]=1-A[i,j]
        T*=0.999
    if s<best_all:
        best_all=s; sc=score(A); print(run,n,sc,flush=True)
        np.save(f"best_{sys.argv[1]}.npy",A)
    if s<0: print("VIOLATION",flush=True); break
