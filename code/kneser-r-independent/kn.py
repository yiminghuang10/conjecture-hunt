import itertools, sys
from math import comb
from ortools.sat.python import cp_model
def construction_best(n,k,r):
    best=0;arg=None
    # block sizes: compositions of n into r positive parts (unordered suffices but cheap anyway)
    def parts(n,r,mn=1):
        if r==1:
            if n>=mn: yield (n,)
            return
        for a in range(mn,n-(r-1)*mn+1):
            for rest in parts(n-a,r-1,a): yield (a,)+rest
    for ms in parts(n,r):
        hr=[range(1,(m+1)//2+1) for m in ms]
        for hs in itertools.product(*hr):
            # count union
            tot=0
            def rec(i,rem,prod,sat):
                nonlocal tot
                if i==r:
                    if rem==0 and sat: tot+=prod
                    return
                m=ms[i];h=hs[i]
                for t in range(0,min(m,rem)+1):
                    # with z: C(m-1,t-1), without: C(m-1,t)
                    for zin,cnt in ((1,comb(m-1,t-1) if t>=1 else 0),(0,comb(m-1,t))):
                        if cnt==0: continue
                        s = (t>=m-h+1) or (zin and t>=h)
                        rec(i+1,rem-t,prod*cnt,sat or s)
            rec(0,k,1,False)
            if tot>best: best=tot;arg=(ms,hs)
    return best,arg
def alpha_r(n,k,r,timelimit=600,hint=None):
    V=list(itertools.combinations(range(n),k)); idx={v:i for i,v in enumerate(V)}
    m=cp_model.CpModel()
    x=[[m.NewBoolVar(f"x{i}_{c}") for c in range(r)] for i in range(len(V))]
    for i in range(len(V)): m.Add(sum(x[i])<=1)
    for i,u in enumerate(V):
        su=set(u)
        for j in range(i+1,len(V)):
            if su.isdisjoint(V[j]):
                for c in range(r): m.AddBoolOr([x[i][c].Not(),x[j][c].Not()])
    # symmetry breaking: vertex 0 color 0 if used
    m.Maximize(sum(x[i][c] for i in range(len(V)) for c in range(r)))
    s=cp_model.CpSolver(); s.parameters.max_time_in_seconds=timelimit; s.parameters.num_workers=4
    st=s.Solve(m)
    return s.ObjectiveValue(), s.BestObjectiveBound(), s.StatusName(st)
if __name__=="__main__":
    n,k,r=map(int,sys.argv[1:4])
    cb=construction_best(n,k,r)
    print("n,k,r",n,k,r,"C(n,k)",comb(n,k),"best construction",cb, flush=True)
    if n==2*k+r-1:
        a=[(k-1)//r+(1 if i<(k-1)%r else 0) for i in range(r)]
        p=1
        for ai in a: p*=comb(2*ai+1,ai)
        print("Conj B value", comb(n,k)-p, flush=True)
    print("alpha_r (obj,bound,status):",alpha_r(n,k,r,float(sys.argv[4]) if len(sys.argv)>4 else 300), flush=True)
