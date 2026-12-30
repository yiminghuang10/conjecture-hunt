import sys
from math import gcd
sys.setrecursionlimit(10000)
def search(n,K):
    best=[0,None]
    def dfs(ws,a,b,used,path):
        # remainder a/b >0
        if len(ws)==1:
            w=ws[0]
            if (w*b)%a==0:
                x=w*b//a
                if x not in used:
                    m=max(max(used) if used else 0,x)
                    if m>best[0]: best[0]=m; best[1]=path+[(w,x)]
            return
        for i,w in enumerate(ws):
            rest=ws[:i]+ws[i+1:]
            x=w*b//a+1   # least x with w/x < a/b
            cnt=0
            while cnt<K:
                if x not in used:
                    na=a*x-w*b; nb=b*x; g=gcd(na,nb); na//=g; nb//=g
                    used.add(x); dfs(rest,na,nb,used,path+[(w,x)]); used.discard(x)
                    cnt+=1
                x+=1
    dfs(list(range(1,n+1)),n,1,set(),[])
    return best
def greedy(n):
    q=n+1; xs=[1,n+1]
    for w in range(n-2,2,-1): x=w*q+1; xs.append(x); q=q*x
    x=1*q+1; xs.append(x); q=q*x  # w=1
    xs.append(2*q); return 2*q
if __name__=='__main__':
    K=int(sys.argv[2]); n=int(sys.argv[1])
    b=search(n,K); print(n,K,'best',b[0],'greedy',greedy(n),'beats' if b[0]>greedy(n) else '', b[1],flush=True)
