import itertools,sys
def ok(S):
    s=set(S)
    for a in S:
        if a+1 in s: return False
    L=sorted(S); k=len(L)
    sums={}
    for i in range(k):
        for j in range(i+1,k):
            t=L[i]+L[j]
            if t in s: return False  # a+b=c
            if t in sums: return False  # a+b=c+d (distinct pairs => distinct 4 elems since sets)
            sums[t]=1
    # 3-AP: a+c=2b
    for i in range(k):
        for j in range(i+1,k):
            if (L[i]+L[j])%2==0 and (L[i]+L[j])//2 in s: return False
    return True
n=int(sys.argv[1]); N=n*n; S=n*(N+1)//2
cnt=0; out=[]
def rec(start,cur,tot):
    global cnt
    if len(cur)==n:
        if tot==S and ok(cur): out.append(tuple(cur))
        return
    rem=n-len(cur)
    for v in range(start,N+1):
        if tot+v*rem>S: break
        # quick partial check
        cur.append(v)
        if ok(cur): rec(v+2,cur,tot+v)
        cur.pop()
rec(1,[],0)
print(n,len(out))
import pickle; pickle.dump(out,open('lines%d.pkl'%n,'wb'))
