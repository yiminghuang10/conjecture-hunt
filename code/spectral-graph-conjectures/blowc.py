import numpy as np
from scipy.optimize import minimize
def R(x,m):
    a=1+np.exp(x)  # >=1
    a=np.concatenate([a]) 
    tot=0
    for i in range(m):
        j=(i+1)%m
        di=a[(i-1)%m]+a[j]; dj=a[i]+a[(j+1)%m]
        tot+=a[i]*a[j]/np.sqrt(di*dj)
    return tot
for m in (8,12,16,20):
    best=1e9
    for s in range(30):
        x0=np.random.randn(m)*2
        r=minimize(R,x0,args=(m,),method='L-BFGS-B')
        best=min(best,r.fun)
    print(m,'cycle R',m/2,'min blowup R',best)
