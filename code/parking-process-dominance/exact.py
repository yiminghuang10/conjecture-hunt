import sys, networkx as nx
from fractions import Fraction
from functools import lru_cache
from itertools import permutations
def analyze(g6):
    G=nx.from_graph6_bytes(g6.encode()); n=G.number_of_nodes()
    assert nx.is_connected(G) and max(d for _,d in G.degree())<=3
    N=[0]*n
    for v in G: N[v]=(1<<v)|sum(1<<u for u in G[v])
    @lru_cache(None)
    def seq(S):  # returns dict size->prob of number of further occupied sites
        if S==0: return {0:Fraction(1)}
        vs=[v for v in range(n) if S>>v&1]; out={}
        for v in vs:
            for k,p in seq(S&~N[v]).items(): out[k+1]=out.get(k+1,0)+p/len(vs)
        return out
    ps=seq((1<<n)-1)
    # static: maximal independent sets = maximal cliques of complement
    H=nx.complement(G); cnt={}
    for c in nx.find_cliques(H): cnt[len(c)]=cnt.get(len(c),0)+1
    tot=sum(cnt.values())
    K=max(list(ps)+list(cnt))
    cs=ct=Fraction(0); rows=[]; viol=[]
    for k in range(K+1):
        cs+=ps.get(k,0); ct+=Fraction(cnt.get(k,0),tot)
        rows.append((k,ct,cs))
        if cs>ct: viol.append(k)
    return G,ps,cnt,tot,rows,viol
for g6 in sys.argv[1:]:
    G,ps,cnt,tot,rows,viol=analyze(g6)
    print(g6,'n=',G.number_of_nodes(),'m=',G.number_of_edges(),'degrees',sorted(d for _,d in G.degree()))
    print(' edges',sorted(G.edges()))
    print(' #maximal independent sets',tot,'by size',dict(sorted(cnt.items())))
    for k,ct,cs in rows: print('  k=%d  P_stat(N<=k)=%s (%.6f)  P_seq(N<=k)=%s (%.6f)'%(k,ct,float(ct),cs,float(cs)))
    print(' VIOLATED at k =',viol)
