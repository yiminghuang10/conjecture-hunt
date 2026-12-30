import sys
from sympy import primerange
N=int(sys.argv[1]); a=int(sys.argv[2]); b=int(sys.argv[3])
S=set(); s=0
for p in primerange(2,3*N):
    s=p-s
    if 0<s<=N: S.add(s)
pw=lambda c:[c**i for i in range(0,64) if c**i<=N]
sh={x+y for x in pw(a) for y in pw(b) if x+y<=N}
fail=[n for n in range(3,N+1) if not any((n-t) in S for t in sh)]
print(a,b,len(fail),fail[:10])
