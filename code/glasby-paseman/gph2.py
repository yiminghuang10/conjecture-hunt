import numpy as np
from scipy.special import gammaln
R=600; cnt=0; out=open('gph2.txt','w')
G=gammaln(np.arange(R+2)+1)
for a in np.concatenate([np.linspace(0.005,3,1200),np.linspace(3,80,400)]):
  la=np.log(a)
  D=np.array([np.max(G[r]-G[:r+1]-G[r::-1]+np.arange(r+1)*la) for r in range(R+1)])
  for m in range(2,R+1):
    i=np.arange(m+1)
    num=np.maximum.accumulate(G[m]-G[i]-G[m-i]+i*la)
    d=np.diff(num-D[:m+1])
    neg=np.where(d<-1e-9)[0]
    if len(neg) and np.any(d[neg[0]:]>1e-9):
        cnt+=1; k=neg[0]+np.argmax(d[neg[0]:]>1e-9)
        if cnt<30: out.write('h nonunimodal a=%.5f m=%d ascent at r=%d\n'%(a,m,k)); out.flush()
out.write('total %d\n'%cnt)
