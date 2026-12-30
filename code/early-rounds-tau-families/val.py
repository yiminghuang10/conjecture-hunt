import sys,subprocess,networkx as nx
sys.path.insert(0,'.'); from tauc import tau
g6=subprocess.run("nauty-geng -q 9 | shuf -n 200 --random-source=<(yes)",shell=True,capture_output=True,text=True,executable='/bin/bash').stdout.split()
bad=0
for s in g6:
    G=nx.from_graph6_bytes(s.encode()); c=tau(9,list(G.edges()))
    out=subprocess.run([f"{sys.argv[1]}"],input=s+"\n",capture_output=True,text=True,args=None) if False else subprocess.run(['./tau','x'],input=s+"\n",capture_output=True,text=True).stdout.split()
    ref=[int(x) for x in out[2].split(',')]
    if ref!=c[1:]: bad+=1; print(s,ref,c)
print('mismatch',bad,'of',len(g6))
