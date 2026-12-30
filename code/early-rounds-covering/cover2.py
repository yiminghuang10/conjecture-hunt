import pickle,sys,itertools,time
n=int(sys.argv[1]); N=n*n; TL=float(sys.argv[2])
L=pickle.load(open('lines%d.pkl'%n,'rb')); M=[sum(1<<v for v in s) for s in L]
full=(1<<(N+1))-2; ok=set(M)
by_min={}
for m in M:
    lo=(m&-m).bit_length()-1; by_min.setdefault(lo,[]).append(m)
covers=[]; t0=time.time()
def rec(used,ch):
    if time.time()-t0>TL: return
    if used==full: covers.append(tuple(ch)); return
    free=full&~used; lo=(free&-free).bit_length()-1
    for m in by_min.get(lo,[]):
        if m&used==0: ch.append(m); rec(used|m,ch); ch.pop()
rec(0,[])
print('exact covers',len(covers),'time',time.time()-t0,flush=True)
# orthogonal pairs: for each cover R, need cover C with |r&c|=1 for all
# index covers by sets
pairs=0
cs=set(covers)
lineset=set(M)
for R in covers:
    # candidate column lines: lines meeting each row exactly once
    cand=[m for m in M if all(bin(m&r).count('1')==1 for r in R)]
    # exact cover with cand
    bm={}
    for m in cand:
        lo=(m&-m).bit_length()-1; bm.setdefault(lo,[]).append(m)
    res=[]
    def rc(used,ch):
        if used==full: res.append(tuple(ch)); return
        free=full&~used; lo=(free&-free).bit_length()-1
        for m in bm.get(lo,[]):
            if m&used==0: ch.append(m); rc(used|m,ch); ch.pop()
    rc(0,[])
    pairs+=len(res)
    for C in res:
        print('ORTHO pair found', flush=True)
        pickle.dump((R,C),open('ortho%d_%d.pkl'%(n,pairs),'wb'))
print('orthogonal pairs',pairs)
