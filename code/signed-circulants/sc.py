import numpy as np, sys, itertools, time
n=int(sys.argv[1])
rho_minus=2*np.sqrt(np.cos(np.pi/n)**2+np.cos(2*np.pi/n)**2)
best=9; bestcfg=None
M=n+1
total=1<<M
B=1<<16
t0=time.time()
idx=np.arange(n)
for start in range(0,total,B):
    codes=np.arange(start,min(total,start+B),dtype=np.int64)
    bits=((codes[:,None]>>np.arange(M))&1)  # B x (n+1)
    tau=1-2*bits[:,:n]; alpha=1-2*bits[:,n]
    a=np.ones((len(codes),n)); a[:,n-1]=alpha   # step-1 edge (i,i+1): a_i ; edge (n-1,0) carries alpha
    b=tau*a*np.roll(a,-1,axis=1)               # step-2 edge (i,i+2): b_i = tau_i a_i a_{i+1}
    A=np.zeros((len(codes),n,n))
    A[:,idx,(idx+1)%n]=a; A[:,(idx+1)%n,idx]=a
    A[:,idx,(idx+2)%n]=b; A[:,(idx+2)%n,idx]=b
    ev=np.linalg.eigvalsh(A)
    r=np.maximum(-ev[:,0],ev[:,-1])
    j=np.argmin(r)
    if r[j]<best: best=r[j]; bestcfg=codes[j]
print(n,'min rho=%.12f'%best,'rho_minus=%.12f'%rho_minus,'diff=%.3e'%(best-rho_minus),'cfg',bestcfg,'time %.0fs'%(time.time()-t0))
