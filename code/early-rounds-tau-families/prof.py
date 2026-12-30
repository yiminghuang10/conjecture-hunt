import sys,networkx as nx,random
sys.path.insert(0,'.'); from tauc import tau
from fam import pg2
def prof(name,G):
    n=G.number_of_nodes(); c=tau(n,list(G.edges()))[1:]
    r=[c[j]**2/(c[j-1]*c[j+1]) for j in range(1,len(c)-1)]
    print(name,n,'g',nx.girth(G),' '.join('%.3f'%x for x in r[:8]),'| argmin j=',r.index(min(r))+2,flush=True)
prof('PG23',pg2(3)); prof('McGee',nx.LCF_graph(24,[12,7,-7],8))
for d,n in [(4,20),(5,20),(6,20),(4,22),(5,22),(6,22),(8,22)]:
    best=None
    for s in range(300):
        G=nx.random_regular_graph(d,n,seed=s)
        if not nx.is_connected(G): continue
        g=nx.girth(G)
        if best is None or g>best[0]: best=(g,G)
    prof(f'rand d={d}',best[1])
