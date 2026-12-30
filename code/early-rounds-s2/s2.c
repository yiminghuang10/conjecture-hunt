#include <stdio.h>
#include <stdlib.h>
#include <math.h>
typedef unsigned long long u64; typedef unsigned __int128 u128;
int main(int c,char**v){ long N=atol(v[1]); u64*s=calloc(N+1,8);
 for(long d=1;d<=N;d++){u64 dd=(u64)d*d; for(long m=d;m<=N;m+=d)s[m]+=dd;}
 for(long m=2;m<=N;m++){ if(s[m]==(u64)m*m+1) continue; // prime
   u64 t=s[m]-1; u64 k=(u64)sqrtl((long double)t); while(k*k>t)k--; while((k+1)*(k+1)<=t)k++;
   if(k*k==t) printf("%ld %llu\n",m,k);}
}
