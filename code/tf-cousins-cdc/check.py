import sys, itertools, networkx as nx
from collections import defaultdict
def g6(s):
    return nx.from_graph6_bytes(s.encode())
def cycles_by_len(G):
    # enumerate simple cycles (undirected) as frozensets with length, via DFS from min vertex
    res=defaultdict(set); n=G.number_of_nodes(); adj={v:set(G[v]) for v in G}
    for s in G:
        stack=[(s,[s])]
        while stack:
            v,path=stack.pop()
            for w in adj[v]:
                if w==s and len(path)>=3:
                    res[len(path)].add(frozenset(path))
                elif w>s and w not in path:
                    stack.append((w,path+[w]))
    return res
def has2disj(cyc,k):
    L=list(cyc.get(k,()))
    for a,b in itertools.combinations(L,2):
        if not (a&b): return True
    return False
def ok(G,H):
    cG,cH=cycles_by_len(G),cycles_by_len(H)
    n=G.number_of_nodes()
    for k in range(3,n//2+1,2):
        if has2disj(cG,k) and (2*k in cH): return k
        if has2disj(cH,k) and (2*k in cG): return k
    return None
groups=defaultdict(list)
for line in open(sys.argv[1]):
    c,g=line.split(); groups[c].append(g)
npairs=0; bad=0; ks=defaultdict(int)
for c,gs in groups.items():
    for a,b in itertools.combinations(gs,2):
        npairs+=1; G,H=g6(a),g6(b)
        k=ok(G,H)
        if k is None:
            bad+=1; print("COUNTEREXAMPLE pair:",a,b, "G cycles", sorted(cycles_by_len(G).keys()), "H cycles", sorted(cycles_by_len(H).keys()))
        else: ks[k]+=1
print("pairs",npairs,"bad",bad,"k-usage",dict(ks))
