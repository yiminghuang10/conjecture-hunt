import random,sys
def detmod(M,p):
    n=len(M); A=[[x%p for x in r] for r in M]; d=1
    for c in range(n):
        piv=next((r for r in range(c,n) if A[r][c]),None)
        if piv is None: return 0
        if piv!=c: A[c],A[piv]=A[piv],A[c]; d=-d
        d=d*A[c][c]%p; inv=pow(A[c][c],-1,p)
        for r in range(c+1,n):
            f=A[r][c]*inv%p
            if f:
                for k in range(c,n): A[r][k]=(A[r][k]-f*A[c][k])%p
    return d%p
def mat(t):  # t[0]=1 diag, t[1..n-1]
    n=len(t); return [[t[abs(i-j)] for j in range(n)] for i in range(n)]
rnd=random.Random(1)
for n in range(3,41):
    res={}
    for p in (2,3,5,7):
        s=set()
        for it in range(300):
            perm=list(range(1,n)); rnd.shuffle(perm)
            s.add(detmod(mat([1]+perm),p))
            if p>2 and {1,p-1}<=s: break
            if p==2 and 1 in s: break
        res[p]=sorted(s)
    flag=[p for p in res if (1 not in res[p] and (p-1) not in res[p])]
    print(n,'no ±1 mod',flag if flag else '-', {p:len(v) for p,v in res.items()} if flag else '')
