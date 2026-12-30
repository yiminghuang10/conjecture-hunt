import sys, itertools
from ortools.sat.python import cp_model
n=int(sys.argv[1]); T=float(sys.argv[2]); N=n*n; S=n*(N+1)//2
m=cp_model.CpModel()
b={(i,j,v):m.NewBoolVar('') for i in range(n) for j in range(n) for v in range(1,N+1)}
for i in range(n):
    for j in range(n): m.AddExactlyOne(b[i,j,v] for v in range(1,N+1))
for v in range(1,N+1): m.AddExactlyOne(b[i,j,v] for i in range(n) for j in range(n))
lines=[[(i,j) for j in range(n)] for i in range(n)]+[[(i,j) for i in range(n)] for j in range(n)]+[[(i,i) for i in range(n)],[(i,n-1-i) for i in range(n)]]
# forbidden patterns
pairs=[(a,a+1) for a in range(1,N)]
trip=[(a,b,c) for a in range(1,N+1) for b in range(a+1,N+1) for c in (a+b,) if c<=N]  # a+b=c
ap=[(a,b,2*b-a) for a in range(1,N+1) for b in range(a+1,N+1) if 2*b-a<=N]
quad=[]
for s in range(3,2*N):
    ps=[(a,s-a) for a in range(1,N+1) if a<s-a<=N]
    for (a,bb),(c,d) in itertools.combinations(ps,2): quad.append((a,bb,c,d))
print(len(pairs),len(trip),len(ap),len(quad),flush=True)
for L in lines:
    y={v:m.NewBoolVar('') for v in range(1,N+1)}
    for v in range(1,N+1): m.Add(sum(b[c[0],c[1],v] for c in L)==y[v])
    m.Add(sum(v*y[v] for v in range(1,N+1))==S)
    for a,c in pairs: m.AddBoolOr([y[a].Not(),y[c].Not()])
    for t in trip+ap: m.Add(sum(y[v] for v in t)<=2)
    for q in quad: m.Add(sum(y[v] for v in q)<=3)
# symmetry: fix nothing
s=cp_model.CpSolver(); s.parameters.max_time_in_seconds=T; s.parameters.num_workers=3
r=s.Solve(m); print(s.StatusName(r),flush=True)
if r in (cp_model.OPTIMAL,cp_model.FEASIBLE):
    M=[[next(v for v in range(1,N+1) if s.Value(b[i,j,v])) for j in range(n)] for i in range(n)]
    for row in M: print(row)
