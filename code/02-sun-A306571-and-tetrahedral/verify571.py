from math import comb, isqrt
import sys
def reps_method1(n):
    # loop over z,y,x; check remainder is pronic via 4r+1 = (2w+1)^2
    sols=[]
    z=0
    while comb(z+7,8)<=n:
        c8=comb(z+7,8); y=0
        while c8+comb(y+5,6)<=n:
            c6=comb(y+5,6); x=0
            while c8+c6+comb(x+3,4)<=n:
                r=n-c8-c6-comb(x+3,4)
                s=isqrt(4*r+1)
                if s*s==4*r+1:
                    sols.append(((s-1)//2,x,y,z))
                x+=1
            y+=1
        z+=1
    return sols
def reps_method2(n):
    # loop over w; check n - w(w+1) is in the set Q of C(x+3,4)+C(y+5,6)+C(z+7,8)
    Q=set()
    z=0
    while comb(z+7,8)<=n:
        y=0
        while comb(z+7,8)+comb(y+5,6)<=n:
            x=0
            while comb(z+7,8)+comb(y+5,6)+comb(x+3,4)<=n:
                Q.add(comb(z+7,8)+comb(y+5,6)+comb(x+3,4)); x+=1
            y+=1
        z+=1
    cnt=0; w=0
    while w*(w+1)<=n:
        if n-w*(w+1) in Q: cnt+=1
        w+=1
    return cnt
for n in map(int,sys.argv[1:]):
    s=reps_method1(n); c2=reps_method2(n)
    print(n,"method1 reps:",len(s),s[:3],"| method2 reps:",c2)
