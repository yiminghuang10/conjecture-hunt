import pickle,sys,itertools
n=int(sys.argv[1]); N=n*n
L=pickle.load(open('lines%d.pkl'%n,'rb')); M=[sum(1<<v for v in s) for s in L]
full=(1<<(N+1))-2
ok=set(M)
by_min={}
for m in M:
    lo=(m&-m).bit_length()-1; by_min.setdefault(lo,[]).append(m)
covers=[]
def rec(used,ch):
    if used==full: covers.append(list(ch)); return
    free=full&~used; lo=(free&-free).bit_length()-1
    for m in by_min.get(lo,[]):
        if m&used==0: ch.append(m); rec(used|m,ch); ch.pop()
rec(0,[])
print('exact covers',len(covers),flush=True)
found=0
for ri,R in enumerate(covers):
    for C in covers:
        if all(bin(r&c).count('1')==1 for r in R for c in C):
            # grid
            cell=[[ (R[i]&C[j]).bit_length()-1 for j in range(n)] for i in range(n)]
            for rp in itertools.permutations(range(n)):
                if rp[0]>rp[-1]: continue
                for cp in itertools.permutations(range(n)):
                    d1=sum(1<<cell[rp[i]][cp[i]] for i in range(n)); d2=sum(1<<cell[rp[i]][cp[n-1-i]] for i in range(n))
                    if d1 in ok and d2 in ok:
                        print('FOUND'); 
                        for i in range(n): print([cell[rp[i]][cp[j]] for j in range(n)])
                        found+=1; sys.exit()
print('orthogonal search done, found',found)
