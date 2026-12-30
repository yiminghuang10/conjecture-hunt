#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
typedef unsigned long long u64; typedef unsigned __int128 u128;
static unsigned *stamp; static unsigned cur=0;
static inline u64 f(u64 k,u64 m){ u64 k2=(u128)k*k%m; u64 k3=(u128)k2*k%m; return (u128)(33%m)*k2%m*((k3+1)%m)%m; }
int isprime(u64 m){ if(m<2) return 0; for(u64 d=2;d*d<=m;d++) if(m%d==0) return 0; return 1;}
int main(int argc,char**argv){ int N=atoi(argv[1]); u64 MAXM=(u64)atoll(argv[2]);
  stamp=calloc(MAXM+1,sizeof(unsigned)); u64 m=1; cur=1; stamp[f(1,1)]=cur; clock_t t0=clock();
  for(int n=2;n<=N;n++){
    u64 r=f(n,m);
    if(stamp[r]==cur){ // collision: advance m
      for(;;){ m++; if(m>MAXM){printf("MAXM at n=%d\n",n);return 1;} cur++; int ok=1;
        for(u64 k=1;k<=(u64)n;k++){ u64 rr=f(k,m); if(stamp[rr]==cur){ok=0;break;} stamp[rr]=cur; }
        if(ok) break; }
    } else stamp[r]=cur;
    if(n>2 && !isprime(m)){ static u64 last=0; if(m!=last){printf("COMPOSITE n=%d a(n)=%llu\n",n,m); fflush(stdout); last=m;} }
    if(n%1000==0){fprintf(stderr,"n=%d a=%llu t=%.0fs\n",n,m,(double)(clock()-t0)/CLOCKS_PER_SEC);}
  }
  printf("done N=%d a(N)=%llu\n",N,m); }
