import networkx as nx, itertools, numpy as np, random
def S(G): return nx.convert_node_labels_to_integers(G)
def paley(q):
    sq={(x*x)%q for x in range(1,q)}; G=nx.Graph(); G.add_nodes_from(range(q))
    G.add_edges_from((i,j) for i in range(q) for j in range(i+1,q) if (j-i)%q in sq); return G
def isprime(p): return p>1 and all(p%d for d in range(2,int(p**.5)+1))
def fam(part):
    gs=[]
    if part==0:  # algebraic / regular
        for d in range(2,11): gs.append(('Q%d'%d,nx.hypercube_graph(d)))
        for q in range(5,400):
            if isprime(q) and q%4==1: gs.append(('Paley%d'%q,paley(q)))
        for n in range(5,13):
            for k in range(2,n//2):
                if n>2*k and __import__('math').comb(n,k)<=800: gs.append(('Kneser%d_%d'%(n,k),nx.kneser_graph(n,k)))
        for n in range(4,30): gs.append(('T%d'%n,nx.line_graph(nx.complete_graph(n))))
        for a in range(2,25):
            for b in range(a,25):
                if a*b<=500: gs.append(('Rook%dx%d'%(a,b),nx.cartesian_product(nx.complete_graph(a),nx.complete_graph(b))))
                if a*b<=500 and a>=2: gs.append(('Tens%dx%d'%(a,b),nx.tensor_product(nx.complete_graph(a),nx.complete_graph(b))))
        for n in range(5,60):
            for k in range(1,(n-1)//2+1):
                gs.append(('GP%d_%d'%(n,k),nx.generalized_petersen_graph(n,k) if hasattr(nx,'generalized_petersen_graph') else nx.petersen_graph()))
                if n>30: break
        for n in range(6,200,7):
            for k in (2,3,4,5,n//4,n//3):
                if 1<k<n//2: gs.append(('Pow%d_%d'%(n,k),nx.circulant_graph(n,range(1,k+1))))
        for n in range(4,120,5): gs.append(('Mob%d'%n,nx.circular_ladder_graph(n))); gs.append(('Ladder%d'%n,nx.ladder_graph(n)))
        for k in range(2,60): gs.append(('Crown%d'%k,nx.complete_bipartite_graph(k,k).copy()))
        for k in range(3,60):
            G=nx.complete_bipartite_graph(k,k); G.remove_edges_from([(i,k+i) for i in range(k)]); gs.append(('CrownM%d'%k,G))
            G=nx.complete_graph(2*k); G.remove_edges_from([(2*i,2*i+1) for i in range(k)]); gs.append(('Cocktail%d'%k,G))
        for k in range(2,40): gs.append(('Turan%d_%d'%(5*k,5),nx.turan_graph(5*k,5)))
        for k in range(3,8): 
            G=nx.mycielski_graph(k); gs.append(('Myc%d'%k,G))
        for n in range(3,40): gs.append(('Friend%d'%n,nx.windmill_graph(n,3) if hasattr(nx,'windmill_graph') else nx.star_graph(n)))
        for n in range(2,12):
            for k in range(3,9): gs.append(('Wind%d_%d'%(n,k),nx.windmill_graph(n,k)))
        for n in range(3,30): gs.append(('Book%d'%n,nx.cartesian_product(nx.star_graph(n),nx.path_graph(2))))
        for p in range(2,15):
            for q in range(p,15): gs.append(('KpxPq%d_%d'%(p,q),nx.cartesian_product(nx.complete_graph(p),nx.path_graph(q)))); gs.append(('KpxCq%d_%d'%(p,q),nx.cartesian_product(nx.complete_graph(p),nx.cycle_graph(max(q,3)))))
    if part==1:  # trees and sparse
        for h in range(2,10):
            for r in (2,3,4):
                if (r**(h+1)-1)//(r-1)<=1500: gs.append(('Bal%d_%d'%(r,h),nx.balanced_tree(r,h)))
        for L in range(2,60,3):
            for legs in (3,4,5,8,12,20):
                if L*legs<=1200:
                    G=nx.star_graph(legs); nxt=legs+1
                    for l in range(1,legs+1):
                        prev=l
                        for t in range(L-1): G.add_edge(prev,nxt); prev=nxt; nxt+=1
                    gs.append(('Spider%d_%d'%(legs,L),G))
        for n in range(10,400,13):
            for a in (2,3,5,10,n//3):
                for b in (2,3,5,10,n//3):
                    G=nx.path_graph(n); m=n
                    for i in range(a-1): G.add_edge(0,m); m+=1
                    for i in range(b-1): G.add_edge(n-1,m); m+=1
                    gs.append(('DBroom%d_%d_%d'%(n,a,b),G))
        for n in range(5,200,6):
            for h in (1,2,3,5):
                G=nx.path_graph(n); m=n
                for i in range(n):
                    for j in range(h): G.add_edge(i,m); m+=1
                gs.append(('Cat%d_%d'%(n,h),G))
        for n in (100,300,600,1000,1500):
            gs.append(('P%d'%n,nx.path_graph(n))); gs.append(('C%d'%n,nx.cycle_graph(n)))
        for n in range(4,300,9):
            for k in (3,4,5,8):
                G=nx.cycle_graph(n); m=n
                for i in range(0,n,max(1,n//k)): G.add_edge(i,m); m+=1
                gs.append(('Sun%d_%d'%(n,k),G))
        for n in range(3,60,4): gs.append(('Corona%d'%n,nx.corona_product(nx.cycle_graph(n),nx.complete_graph(2)) if hasattr(nx,'corona_product') else nx.cycle_graph(n)))
    if part==2:  # random regular & misc
        rng=random.Random(5)
        for d in (3,4,5,6,8,10,16):
            for n in (20,40,80,160,320):
                if n*d%2==0 and d<n: 
                    for s in range(3): gs.append(('RR%d_%d_%d'%(d,n,s),nx.random_regular_graph(d,n,seed=rng.randrange(1<<30))))
        for n in (30,60,120,250):
            for r in (0.15,0.25,0.4):
                G=nx.random_geometric_graph(n,r,seed=rng.randrange(1<<30))
                if nx.is_connected(G): gs.append(('RGG%d_%s'%(n,r),G))
        for n in (30,60,120,250):
            for m in (1,2,3,5):
                gs.append(('BA%d_%d'%(n,m),nx.barabasi_albert_graph(n,m,seed=rng.randrange(1<<30))))
        # line graphs of trees/various
        for G0 in [nx.balanced_tree(2,h) for h in range(2,8)]+[nx.complete_bipartite_graph(a,b) for a in range(2,10) for b in range(a,14)]+[nx.petersen_graph(),nx.dodecahedral_graph(),nx.icosahedral_graph(),nx.heawood_graph(),nx.tutte_graph(),nx.desargues_graph()]:
            gs.append(('Line',nx.line_graph(G0))); gs.append(('G0',G0))
        # complements of paths / cycles / sparse
        for n in range(5,120,4): 
            for H in (nx.path_graph(n),nx.cycle_graph(n),nx.star_graph(n-1)): 
                C=nx.complement(H)
                if nx.is_connected(C): gs.append(('co',C))
        # cliques in chains with paths of length L
        for a in (3,5,8,12,20):
            for k in (2,3,4,6):
                for L in (1,2,4,8,16):
                    G=nx.Graph(); off=0; prevend=None
                    for c in range(k):
                        K=nx.complete_graph(a); G=nx.disjoint_union(G,K); start=off; off+=a
                        if prevend is not None:
                            nx.add_path(G,[prevend]+list(range(off,off+L-1))+[start]); off+=L-1
                        prevend=start+a-1
                    gs.append(('CliqueChain%d_%d_%d'%(a,k,L),G))
    return [(nm,S(G)) for nm,G in gs if nx.is_connected(G) and G.number_of_nodes()>=2]
