import sys,itertools,time,networkx as nx
sys.path.insert(0,'.'); from tauc import tau,analyze
def pg2(q):
    # prime q only
    pts=[]
    for v in itertools.product(range(q),repeat=3):
        if any(v):
            # normalize: first nonzero =1
            i=next(k for k in range(3) if v[k]); inv=pow(v[i],-1,q); w=tuple(x*inv%q for x in v)
            if w not in pts: pts.append(w)
    G=nx.Graph()
    for a,p in enumerate(pts):
        for b,l in enumerate(pts):
            if sum(x*y for x,y in zip(p,l))%q==0: G.add_edge(('p',a),('l',b))
    return nx.convert_node_labels_to_integers(G)
def run(name,G):
    t=time.time(); n=G.number_of_nodes()
    c=tau(n,list(G.edges())); u,lc,mr=analyze(c)
    print(name,n,'girth',nx.girth(G),'unimodal',u,'nonLC at',lc,'min LC ratio %.6f'%mr,'%.1fs'%(time.time()-t),flush=True)
    return c
if __name__=='__main__':
    run('Petersen',nx.petersen_graph())
    run('Heawood',nx.heawood_graph())
    run('McGee',nx.LCF_graph(24,[12,7,-7],8))
    run('PG(2,3) incidence',pg2(3))
