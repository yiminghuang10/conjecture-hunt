import numpy as np
from scipy.special import gammaln
R=500; G=gammaln(np.arange(R+2)+1); bad=0
for A in range(1,21):
  la=np.log(A)
  T=[G[r]-G[:r+1]-G[r::-1]+np.arange(r+1)*la for r in range(R+1)]
  for l in [1,2,3,4,6,10,20,40,100,300,1000,10**5]:
    D=np.array([np.logaddexp.reduce(l*t) for t in T])
    for m in range(2,R+1):
      i=np.arange(m+1)
      x=np.logaddexp.accumulate(l*(G[m]-G[i]-G[m-i]+i*la))-D[:m+1]
      r=int(np.argmax(x)); r0=(A*m+A+2)//(2*A+1)
      s=np.sort(x)
      if abs(r-r0)>1:
        bad+=1
        if bad<20: print('PEAK OFF a=%d l=%d m=%d argmax=%d formula=%d gap=%.3g'%(A,l,m,r,r0,s[-1]-s[-2]),flush=True)
      elif s[-1]-s[-2]<1e-9*abs(s[-1]) and l<10**5: print('TIE? a=%d l=%d m=%d'%(A,l,m))
print('bad',bad)
