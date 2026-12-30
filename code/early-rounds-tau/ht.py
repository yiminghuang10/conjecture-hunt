import itertools,sys
def per(t,s,n):
    # t[0..n-1] diagonals, s subdiagonal; P[m]=sum_{k=1..m} t[k-1] s^(k-1) P[m-k]
    P=[1]+[0]*n
    for m in range(1,n+1):
        P[m]=sum(t[k-1]*s**(k-1)*P[m-k] for k in range(1,m+1))
    return P[n]
def brute(n):
    import numpy as np
    best=None;worst=None
    for p in itertools.permutations(range(1,n+2)):
        s=p[0];t=p[1:]
        v=per(t,s,n)
        if best is None or v>best[0]:best=(v,p)
        if worst is None or v<worst[0]:worst=(v,p)
    return best,worst
# check recurrence against direct permanent
import itertools
def directper(M):
    n=len(M);tot=0
    for p in itertools.permutations(range(n)):
        pr=1
        for i in range(n): pr*=M[i][p[i]]
        tot+=pr
    return tot
t=[3,1,4,5];s=2;n=4
M=[[ (t[j-i] if j-i>=0 else (s if j-i==-1 else 0)) for j in range(n)] for i in range(n)]


