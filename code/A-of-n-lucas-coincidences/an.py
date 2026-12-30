# |A(n)|<=3 conjecture (arXiv 2603.17434): extra elements of A(n) <-> n = u_j(k), j>=3, k>=3, u_0=0,u_1=1,u_{j+1}=k u_j - u_{j-1}
# |A(n)|>=4 iff n = u_i(k) = u_j(m) with k != m, i,j >= 3.  u_3(k)=k^2-1, u_4(k)=k^3-2k.
import sys
from math import isqrt
B=10**int(sys.argv[1])
def icbrt(v):
    x=int(round(v**(1/3)))
    while x**3>v: x-=1
    while (x+1)**3<=v: x+=1
    return x
vals={}
k=3
while k**4 <= 2*B:
    a,b=k, k*k-1; j=3
    while True:
        a,b=b,k*b-a; j+=1   # b = u_j
        if b>B: break
        if j>=5: vals.setdefault(b,[]).append((k,j))
    k+=1
print('terms with j>=5:',len(vals))
hits=0
for n,lst in vals.items():
    if len(lst)>1: print('DUP j>=5',n,lst); hits+=1
    s=isqrt(n+1)
    if s*s==n+1: print('HIT u3',n,lst,'k=',s); hits+=1
    # u_4(m)=m^3-2m=n
    m=icbrt(n)
    for mm in (m,m+1,m+2):
        if mm**3-2*mm==n: print('HIT u4',n,lst,'m=',mm); hits+=1
print('hits',hits)
