import sys,subprocess
from math import comb,factorial
def avec(n,edges):
    inp=f"{n} {len(edges)}\n"+"\n".join(f"{a} {b}" for a,b in edges)+"\n"
    r=subprocess.run(['./chrom'],input=inp,capture_output=True,text=True)
    if r.returncode: raise RuntimeError(r.stderr)
    return [int(x) for x in r.stdout.split()]
def lah(i,k):
    if k==0: return 1 if i==0 else 0
    return comb(i-1,k-1)*factorial(i)//factorial(k)
def tau(n,edges):
    a=avec(n,edges)
    return [sum((-1)**(n-i)*a[i]*lah(i,k) for i in range(k,n+1)) for k in range(n+1)]
def analyze(c):
    n=len(c)-1; cc=c[1:]
    # unimodal?
    k=0
    while k<n-1 and cc[k+1]>=cc[k]: k+=1
    while k<n-1 and cc[k+1]<=cc[k]: k+=1
    uni = (k==n-1)
    lc=[j for j in range(1,n-1) if cc[j]**2<cc[j-1]*cc[j+1]]
    minr=min(cc[j]**2/(cc[j-1]*cc[j+1]) for j in range(1,n-1)) if n>2 else None
    return uni,lc,minr
