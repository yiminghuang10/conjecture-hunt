import numpy as np, itertools
def ev(A):
    L=np.diag(A.sum(1))-A
    la=np.linalg.eigvalsh(A)[::-1]; mu=np.linalg.eigvalsh(L)[::-1]
    return la[1],mu[1]
def g(A):
    l2,m2=ev(A); return 2**np.sqrt(max(m2,0))-l2, l2, m2
def two(a,b,bridge=1):
    n=a+b+bridge-1
    A=np.zeros((n,n))
    for i in range(a):
        for j in range(i+1,a): A[i,j]=A[j,i]=1
    for i in range(a+bridge-1,n):
        for j in range(i+1,n): A[i,j]=A[j,i]=1
    # path from a-1 to a+bridge-1
    for t in range(a-1,a+bridge-1): A[t,t+1]=A[t+1,t]=1
    return A
best=[]
for a in range(5,16):
  for b in range(a,16):
    for br in (1,2,3):
      v=g(two(a,b,br)); best.append((v[0],a,b,br,v[1],v[2]))
best.sort(); [print(x) for x in best[:12]]
