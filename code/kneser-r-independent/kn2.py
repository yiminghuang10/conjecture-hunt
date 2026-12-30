import itertools, sys
from math import comb
from ortools.sat.python import cp_model
def alpha_r(n,k,r,timelimit, lb=None):
    V=list(itertools.combinations(range(n),k)); idx={v:i for i,v in enumerate(V)}
    m=cp_model.CpModel()
    x=[[m.NewBoolVar(f"x{i}_{c}") for c in range(r)] for i in range(len(V))]
    for i in range(len(V)): m.AddAtMostOne(x[i])
    # maximal cliques of Kneser graph containing pairs: use all sets of floor(n/k) pairwise disjoint k-sets
    q=n//k
    cl=set()
    for comb_ in itertools.combinations(range(len(V)),2):
        pass
    # generate cliques: partitions of a q*k subset into q blocks
    def gen(rem, cur):
        if len(cur)==q:
            cl.add(tuple(sorted(cur))); return
        f=min(rem)
        for rest in itertools.combinations(sorted(rem-{f}),k-1):
            b=(f,)+rest
            gen(rem-set(b), cur+[idx[tuple(sorted(b))]])
    for S in itertools.combinations(range(n),q*k): gen(set(S),[])
    print("cliques",len(cl),flush=True)
    covered=set()
    for C in cl:
        for c in range(r): m.AddAtMostOne([x[i][c] for i in C])
        for a,b in itertools.combinations(C,2): covered.add((a,b))
    for i,u in enumerate(V):
        su=set(u)
        for j in range(i+1,len(V)):
            if su.isdisjoint(V[j]) and (i,j) not in covered:
                for c in range(r): m.AddBoolOr([x[i][c].Not(),x[j][c].Not()])
    ekr=comb(n-1,k-1)
    sz=[sum(x[i][c] for i in range(len(V))) for c in range(r)]
    for c in range(r): m.Add(sz[c]<=ekr)
    for c in range(r-1): m.Add(sz[c]>=sz[c+1])
    m.Add(x[0][0]==1)
    tot=sum(sz)
    if lb is not None: m.Add(tot>=lb)
    m.Maximize(tot)
    s=cp_model.CpSolver(); s.parameters.max_time_in_seconds=timelimit; s.parameters.num_workers=4
    st=s.Solve(m)
    return s.ObjectiveValue(), s.BestObjectiveBound(), s.StatusName(st)
if __name__=="__main__":
    n,k,r=map(int,sys.argv[1:4]); T=float(sys.argv[4]); lb=int(sys.argv[5]) if len(sys.argv)>5 else None
    print(n,k,r,alpha_r(n,k,r,T,lb),flush=True)
