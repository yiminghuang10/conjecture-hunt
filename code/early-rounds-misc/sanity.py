import networkx as nx, itertools, random, subprocess
def g6(G): return nx.to_graph6_bytes(G,header=False).decode().strip()
def g2(G):
    V=list(G); n=len(V)
    for k in range(n+1):
        for D in itertools.combinations(V,k):
            S=set(D)
            if all(v in S or sum(1 for u in G[v] if u in S)>=2 for v in V): return k
def idom(G):
    V=list(G)
    for k in range(1,len(V)+1):
        for D in itertools.combinations(V,k):
            S=set(D)
            if all(not(set(G[v])&S) for v in S) and all(v in S or set(G[v])&S for v in V): return k
random.seed(1)
for t in range(300):
    n=random.randint(4,8); G=nx.gnp_random_graph(n,random.random()*0.7+0.2)
    if not nx.is_connected(G): continue
    print(g6(G), g2(G), idom(G), len(nx.max_weight_matching(G,maxcardinality=True)))
