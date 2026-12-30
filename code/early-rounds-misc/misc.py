import sys
from sympy import divisor_sigma, divisor_count, isprime, gcd, factorint
from fractions import Fraction
which=sys.argv[1]
if which=='388277':
    for k in range(1,3*10**6,2):
        f=factorint(2*k); s=1; d=1
        for p,e in f.items(): s*= (p**(e+1)-1)//(p-1); d*=e+1
        num=Fraction(s,2*k).numerator
        if d>=num and k%3: print('CE',k); break
    print('done388277')
if which=='394757':
    for k in range(4,5*10**7,6):
        if isprime(k-1) and isprime(k+1):
            g=gcd(k,divisor_sigma(k))
            if isprime(g) and (k%18 or g not in (2,3)): print('CE',k,g)
    print('done394757')
