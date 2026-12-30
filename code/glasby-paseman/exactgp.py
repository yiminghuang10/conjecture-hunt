import sys
from math import comb
from fractions import Fraction
def x(m,l,a,r): return Fraction(sum((comb(m,i)*a**i)**l for i in range(r+1)), sum((comb(r,i)*a**i)**l for i in range(r+1)))
a,l,m=map(int,sys.argv[1:4])
xs=[x(m,l,a,r) for r in range(m+1)]
mx=max(xs); arg=[r for r in range(m+1) if xs[r]==mx]
srt=sorted(range(m+1),key=lambda r:xs[r])
print('a=%d l=%d m=%d argmax set'%(a,l,m),arg,'formula',(a*m+a+2)//(2*a+1),'top two r',srt[-1],srt[-2],'relative gap',float((xs[srt[-1]]-xs[srt[-2]])/xs[srt[-1]]))
