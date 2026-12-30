# Independent check: P_seq(final = I) via counting permutations in which greedy returns I,
# i.e. every v not in I is preceded by some neighbour in I. Static law from brute-force subset enumeration.
import sys, networkx as nx
from fractions import Fraction
from math import factorial
for g6 in sys.argv[1:]:
    G=nx.from_graph6_bytes(g6.encode()); n=G.number_of_nodes(); V=range(n)
    adj=[sum(1<<u for u in G[v]) for v in V]
    mis=[]
    for S in range(1<<n):
        ok=all(not(S>>v&1 and adj[v]&S) for v in V)
        if ok and all((S>>v&1) or (adj[v]&S) for v in V): mis.append(S)
    sizes={}
    for S in mis: sizes.setdefault(bin(S).count('1'),[]).append(S)
    print(g6,'maximal independent sets by size:',{k:len(v) for k,v in sorted(sizes.items())})
    def perms_giving(I):
        f=[0]*(1<<n); f[0]=1
        for S in range(1<<n):
            if not f[S]: continue
            for v in V:
                if S>>v&1: continue
                if (I>>v&1) or (adj[v]&I&S): f[S|1<<v]+=f[S]
        return f[(1<<n)-1]
    kmin=min(sizes); tot=len(mis)
    cnt=sum(perms_giving(I) for I in sizes[kmin])
    pseq=Fraction(cnt,factorial(n)); pstat=Fraction(len(sizes[kmin]),tot)
    I=sizes[kmin][0]
    print(' smallest size',kmin,'set',[v for v in V if I>>v&1])
    print(' P_seq(N<=%d) = %d/%d! = %s = %.6f'%(kmin,cnt,n,pseq,float(pseq)))
    print(' P_stat(N<=%d) = %s = %.6f'%(kmin,pstat,float(pstat)))
    print(' sequential dominance fails:',pseq>pstat)
