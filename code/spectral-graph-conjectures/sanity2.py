import ev, lang, csv, networkx as nx
idx={r['id']:r for r in csv.DictReader(open('preuves_spectrales/index_conjectures.csv'))}
ok=bad=0
for f in ['contre_exemples_bakeas.txt','contre_exemples_kumar.txt','contre_exemples_gadi.txt','contre_exemples_tezcan.txt']:
  for line in open('preuves_spectrales/'+f):
    if line.startswith('#') or not line.strip(): continue
    p=line.split(); cid=p[0]; g6=p[-1]
    try: G=nx.from_graph6_bytes(g6.encode())
    except Exception as e: print('skip',f,cid,e); continue
    r=idx[cid]; e=lang.parse(r['formule_prefixe']); g=ev.inv(G)
    x,y=ev.comp(e[1])(g,None),ev.comp(e[2])(g,None)
    if x>y: ok+=1
    else: bad+=1; print('NOT',f,cid,r['enonce'],x,y)
print(ok,bad)
