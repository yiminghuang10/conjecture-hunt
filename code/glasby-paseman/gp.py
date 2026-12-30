# Screen Conjecture 1.1 (a),(c) of arXiv 2604.14639: x_r = sum_{i<=r}(C(m,i)a^i)^l / sum_{i<=r}(C(r,i)a^i)^l
import numpy as np, sys
from scipy.special import gammaln
def seq(m,l,a):
    la=np.log(a); i=np.arange(m+1)
    lc=gammaln(m+1)-gammaln(i+1)-gammaln(m-i+1)
    num=np.logaddexp.accumulate(l*(lc+i*la))
    den=np.empty(m+1)
    for r in range(m+1):
        j=np.arange(r+1); t=l*(gammaln(r+1)-gammaln(j+1)-gammaln(r-j+1)+j*la)
        den[r]=np.logaddexp.reduce(t)
    return num-den
def nonunimodal(x,tol):
    d=np.diff(x); # find a descent followed by an ascent
    down=False
    for k,v in enumerate(d):
        if v< -tol: down=True
        elif v> tol and down: return k
    return None
hits=[]
avals=sorted(set([p/q for p in range(1,13) for q in range(1,13)]+[0.05,0.02,0.01,20,30,50,100]))
M=int(sys.argv[1]); Ls=[int(x) for x in sys.argv[2].split(',')]
for a in avals:
  for l in Ls:
    for m in range(2,M+1):
        x=seq(m,l,a); k=nonunimodal(x,1e-9*max(1,abs(x).max()))
        if k is not None:
            print('NONUNIMODAL a=%g l=%d m=%d at r=%d'%(a,l,m,k),flush=True); hits.append((a,l,m)); break
        if a==int(a):
            A=int(a); r0=(A*m+A+2)//(2*A+1); r=int(np.argmax(x))
            srt=np.sort(x)
            if abs(r-r0)>1 and srt[-1]-srt[-2]>1e-9*max(1,abs(x).max()): print('PEAK a=%d l=%d m=%d argmax=%d expected %d±1'%(A,l,m,r,r0),flush=True)
print('done',len(hits))
