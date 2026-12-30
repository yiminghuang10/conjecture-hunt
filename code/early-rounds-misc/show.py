import re,sys
t=open(sys.argv[1]).read();seen=set()
cur=None;N={};C={}
for l in t.split('\n'):
    m=re.match(r'%(\w) (A\d{6}) ?(.*)',l)
    if not m: continue
    k,a,s=m.groups()
    if k=='N':N.setdefault(a,s)
    if k in 'CF' and re.search(r'onjectur|counterexample|verified|checked',s): C.setdefault(a,[]); (s in C[a]) or C[a].append(s)
for a in C: print(a,N.get(a,'')[:200],'\n    ','\n     '.join(x[:330] for x in C[a][:4]))
