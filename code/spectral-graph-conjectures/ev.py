import numpy as np, networkx as nx, csv, sys, math, pickle
from scipy.sparse.csgraph import shortest_path
import lang
np.seterr(all='ignore')
def inv(G):
    G=nx.convert_node_labels_to_integers(G); A=nx.to_numpy_array(G); n=len(A)
    deg=A.sum(1); L=np.diag(deg)-A
    ea=np.linalg.eigvalsh(A); el=np.linalg.eigvalsh(L)
    rA=np.linalg.matrix_rank(A,tol=1e-7); rL=n-1
    D=shortest_path(A,unweighted=True,directed=False); ecc=D.max(1)
    s,t=np.nonzero(np.triu(A,1))
    du=deg[s]; dv=deg[t]
    R=np.sum(1/np.sqrt(du*dv))
    g=dict(rA=float(rA),rL=float(rL),l1=ea[-1],l2=ea[-2],mu1=el[-1],mu2=el[-2],sA=0.0,sL=deg.sum(),R=R,rad=ecc.min(),dia=ecc.max())
    # vertex arrays
    g['deg_v']=deg; g['temp_v']=deg/(n-deg)
    # edge arrays both orientations
    g['E_deg_u']=np.concatenate([du,dv]); g['E_deg_v']=np.concatenate([dv,du])
    g['n']=n
    return g
def comp(e):
    t=e[0]
    if t=='const': c=float(e[1]); return lambda g,ctx: c
    if t=='atom':
        a=e[1]
        if a in lang.GLOBAL_ATOMS: return lambda g,ctx: g[a]
        if a in ('deg_v','temp_v','deg_u','temp_u','w_uv'):
            def f(g,ctx,a=a):
                if ctx=='v':
                    if a=='deg_v': return g['deg_v']
                    if a=='temp_v': return g['temp_v']
                    raise KeyError(a)
                if ctx=='e':
                    du,dv=g['E_deg_u'],g['E_deg_v']; n=g['n']
                    return {'deg_v':dv,'deg_u':du,'temp_v':dv/(n-dv),'temp_u':du/(n-du),'w_uv':1/np.sqrt(du*dv)}[a]
                raise KeyError(a)
            return f
        raise KeyError(a)
    if t=='maxv': b=comp(e[1]); return lambda g,ctx: np.max(np.asarray(b(g,'v'))*np.ones(g['n']))
    if t=='maxe': b=comp(e[1]); return lambda g,ctx: np.max(np.asarray(b(g,'e'))*np.ones(len(g['E_deg_u'])))
    if t=='log': a=comp(e[1]); return lambda g,ctx: np.log(a(g,ctx))
    if t=='sqrt': a=comp(e[1]); return lambda g,ctx: np.sqrt(a(g,ctx))
    a=comp(e[1]); b=comp(e[2])
    if t=='+': return lambda g,ctx: a(g,ctx)+b(g,ctx)
    if t=='-': return lambda g,ctx: a(g,ctx)-b(g,ctx)
    if t=='*': return lambda g,ctx: a(g,ctx)*b(g,ctx)
    if t=='/': return lambda g,ctx: np.divide(a(g,ctx),b(g,ctx))
    if t=='^': return lambda g,ctx: np.power(np.float64(a(g,ctx)),b(g,ctx))
def load_open():
    rows=[r for r in csv.DictReader(open('preuves_spectrales/index_conjectures.csv')) if r['statut']=='ouverte']
    out=[]
    for r in rows:
        p=lang.parse(r['formule_prefixe']); out.append((int(r['id']),r['enonce'],comp(p[1]),comp(p[2])))
    return out
