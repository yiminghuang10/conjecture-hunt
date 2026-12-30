import ev, lang, csv, networkx as nx, numpy as np
rows=[r for r in csv.DictReader(open('preuves_spectrales/index_conjectures.csv')) if r['statut'].startswith('réfutée (') and r['statut'] not in ('réfutée (base de graphes)','réfutée (grands graphes)','réfutée (asymptotiquement)') and r['contre_exemple']]
print(len(rows)); ok=bad=skip=0
import random; random.seed(0)
for r in random.sample(rows,min(150,len(rows))):
    ce=r['contre_exemple'].strip()
    try: G=nx.from_graph6_bytes(ce.encode())
    except Exception as e: skip+=1; continue
    if G.number_of_nodes()>600: skip+=1; continue
    p=lang.parse(r['formule_prefixe']); a=ev.comp(p[1]); b=ev.comp(p[2]); g=ev.inv(G)
    x,y=a(g,None),b(g,None)
    if x>y+1e-9: ok+=1
    else: bad+=1; print('NOT',r['id'],r['statut'],r['enonce'],x,y)
print(ok,bad,skip)
