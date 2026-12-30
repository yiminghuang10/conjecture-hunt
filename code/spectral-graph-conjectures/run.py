import ev, zoo, sys, numpy as np, pickle, time
part=int(sys.argv[1]); C=ev.load_open(); G=zoo.fam(part); print(part,len(G),flush=True)
best={}  # id -> (margin, name)
viol=[]
t=time.time()
for nm,g in G:
    if g.number_of_nodes()>1600: continue
    try: I=ev.inv(g)
    except Exception as e: print('err',nm,e); continue
    for cid,s,a,b in C:
        x=a(I,None); y=b(I,None)
        try: x=float(x); y=float(y)
        except: continue
        if not (np.isfinite(x) and np.isfinite(y)): continue
        mg=y-x
        if cid not in best or mg<best[cid][0]: best[cid]=(mg,nm,g.number_of_nodes())
        if mg< -1e-7*max(1,abs(y)): viol.append((cid,s,nm,g.number_of_nodes(),x,y))
pickle.dump((best,viol),open('res%d.pkl'%part,'wb'))
print('done',part,len(viol),time.time()-t)
seen=set()
for v in viol:
    if v[0] in seen: continue
    seen.add(v[0]); print('VIOL',v)
