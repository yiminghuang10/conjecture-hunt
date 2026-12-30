import numpy as np, sys, networkx as nx
from scipy.sparse.csgraph import shortest_path
rng=np.random.default_rng(int(sys.argv[1]))
def sc(A):
    D=shortest_path(A,unweighted=True,directed=False)
    if np.isinf(D).any(): return -1e9
    e=D.max(1); r=e.min(); d=e.max(); deg=A.sum(1)
    s,t=np.nonzero(np.triu(A,1)); R=np.sum(1/np.sqrt(deg[s]*deg[t]))
    return (r*r-1-d*R)/r   # >0 violation (normalized)
best=-9
for run in range(300):
    n=int(rng.integers(10,40))
    G=nx.cycle_graph(n) if rng.random()<0.5 else nx.random_labeled_tree(n,seed=int(rng.integers(1<<30)))
    A=nx.to_numpy_array(G); s=sc(A); T=0.3
    for it in range(4000):
        i,j=rng.integers(0,n,2)
        if i==j: continue
        A[i,j]=A[j,i]=1-A[i,j]; s2=sc(A)
        if s2>s or rng.random()<np.exp((s2-s)/T): s=s2
        else: A[i,j]=A[j,i]=1-A[i,j]
        T*=0.998
    if s>best:
        best=s; np.save('rr_%s.npy'%sys.argv[1],A); print(run,n,s,sorted(A.sum(1).astype(int).tolist()),flush=True)
    if s>0: print("VIOL",flush=True)
