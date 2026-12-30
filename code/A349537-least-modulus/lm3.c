#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>
typedef unsigned long long u64;
#define HB 17
#define HS (1u<<HB)
typedef struct { u64 key[HS]; unsigned st[HS]; unsigned cur; } HT;
static inline u64 f(u64 k,u64 m){ u64 k2=k*k%m; u64 k3=k2*k%m; return (33%m)*k2%m*((k3+1)%m)%m; }
static int test(HT*h,u64 m,u64 n){ h->cur++; unsigned c=h->cur;
  for(u64 k=1;k<=n;k++){ u64 r=f(k,m); unsigned s=(unsigned)((r*0x9E3779B97F4A7C15ULL)>>(64-HB));
    while(h->st[s]==c){ if(h->key[s]==r) return 0; s=(s+1)&(HS-1);} h->st[s]=c; h->key[s]=r; }
  return 1; }
int isprime(u64 m){ if(m<2) return 0; for(u64 d=2;d*d<=m;d++) if(m%d==0) return 0; return 1;}
int main(int argc,char**argv){ u64 N=atoll(argv[1]); u64 n0=argc>2?atoll(argv[2]):1, m=argc>3?atoll(argv[3]):1;
  int T=omp_get_max_threads(); HT*H=calloc(T,sizeof(HT)); double t0=omp_get_wtime(); u64 last=0;
  for(u64 n=n0;n<=N;n++){
    if(test(&H[0],m,n)) goto ok;
    for(;;){ int found=-1; int B=T*8; int res[256];
      #pragma omp parallel for schedule(dynamic,1)
      for(int i=0;i<B;i++){ res[i]=test(&H[omp_get_thread_num()],m+1+i,n); }
      for(int i=0;i<B;i++) if(res[i]){found=i;break;}
      if(found>=0){ m=m+1+found; break;} m+=B; }
    ok:
    if(n>2 && m!=last){ last=m; if(!isprime(m)){printf("COMPOSITE n=%llu a(n)=%llu\n",n,m); fflush(stdout);} }
    if(n%1000==0){fprintf(stderr,"n=%llu a=%llu t=%.0fs\n",n,m,omp_get_wtime()-t0);}
  }
  printf("done N=%llu a(N)=%llu\n",N,m); }
