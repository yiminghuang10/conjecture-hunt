// A340274: n = x+y+z, x,y,z>=1, 3x^2y^2+5y^2z^2+8z^2x^2 square. Check primes p in [lo,hi].
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
typedef unsigned __int128 u128; typedef unsigned long long u64;
static int issq(u128 v){ long double r=sqrtl((long double)v); u128 s=(u128)r; for(int d=-1;d<=1;d++){u128 q=s+d; if(q*q==v) return 1;} return 0;}
int main(int c,char**v){ u64 lo=atoll(v[1]),hi=atoll(v[2]);
 char*comp=calloc(hi+1,1); for(u64 i=2;i*i<=hi;i++) if(!comp[i]) for(u64 j=i*i;j<=hi;j+=i) comp[j]=1;
 long nf=0, np=0; u64 hardest=0; long double maxw=0;
 #pragma omp parallel for schedule(dynamic,1) reduction(+:nf,np)
 for(u64 p=lo;p<=hi;p++){ if(comp[p]||p<3) continue; np++;
   int found=0; u64 tries=0;
   for(u64 x=1;x<p-1&&!found;x++) for(u64 y=1;x+y<p&&!found;y++){ u64 z=p-x-y; tries++;
      u128 X=(u128)x*x,Y=(u128)y*y,Z=(u128)z*z;
      if(issq(3*X*Y+5*Y*Z+8*Z*X)) found=1; }
   if(!found){ nf++;
     #pragma omp critical
     { printf("FAIL p=%llu\n",p); fflush(stdout);} }
 }
 printf("range [%llu,%llu] primes=%ld failures=%ld\n",lo,hi,np,nf);
}
