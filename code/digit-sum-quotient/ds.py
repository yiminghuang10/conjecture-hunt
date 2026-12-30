import sys
def dsum(m,b):
    s=0
    while m: m,r=divmod(m,b); s+=r
    return s
def ndig(m,b):
    d=0
    while m: m//=b; d+=1
    return d
def children(a,b):
    out=[]; s=1
    while True:
        m=a*s
        if s>(b-1)*ndig(m,b): break
        if m!=a and dsum(m,b)==s: out.append((m,s))
        s+=1
    return out
def ispow(s,b):
    if s<b: return False
    while s%b==0: s//=b
    return s==1
b=int(sys.argv[1]); LIM=int(sys.argv[2])
front=[1]; nodes=1; depth=0; hit=None
while front and nodes<LIM:
    nf=[]
    for a in front:
        for m,s in children(a,b):
            nf.append(m); nodes+=1
            if ispow(s,b): hit=(depth+1,m,s); break
        if hit: break
    if hit: break
    front=nf; depth+=1
print("base",b,"nodes",nodes,"depth",depth,"front",len(front),"POWHIT" if hit else "", hit if hit else "")
