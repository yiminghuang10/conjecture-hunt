// least m such that f(k) (k=1..n) pairwise distinct mod m ; f(k)=33 k^2 (k^3+1)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64; typedef unsigned __int128 u128;
static int *stamp; static int cur=0;
static inline u64 f(u64 k,u64 m){ u64 k2=(u128)k*k%m; u64 k3=(u128)k2*k%m; return (u128)(33%m)*k2%m*((k3+1)%m)%m; }
int isprime(u64 m){ if(m<2) return 0; for(u64 d=2;d*d<=m;d++) if(m%d==0) return 0; return 1;}
int main(int argc,char**argv){ int N=atoi(argv[1]); u64 MAXM=(u64)atoll(argv[2]); int pr=argc>3?atoi(argv[3]):0;
  stamp=calloc(MAXM+1,sizeof(int)); u64 m=1; int bad=0;
  for(int n=1;n<=N;n++){
    for(;;){ // test m for k=1..n
      cur++; int ok=1;
      if(m>MAXM){printf("MAXM exceeded at n=%d\n",n);return 1;}
      for(u64 k=1;k<=(u64)n;k++){ u64 r=f(k,m); if(stamp[r]==cur){ok=0;break;} stamp[r]=cur; }
      if(ok) break; m++;
    }
    if(n<=pr) printf("%llu%s",m,n==pr?"\n":", ");
    if(n>2 && !isprime(m)){ printf("COMPOSITE n=%d a(n)=%llu\n",n,m); fflush(stdout); if(++bad>20) return 0;}
    if(n%10000==0){fprintf(stderr,"n=%d a=%llu\n",n,m);}
  }
  printf("done N=%d a(N)=%llu\n",N,m); }
