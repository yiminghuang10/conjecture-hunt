// n = c*t(w) + t(x)+t(y)+t(z), t(x)=x(x+1)(x+2)/6. Report n<=N with no representation.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef unsigned long long u64;
int main(int argc,char**argv){ u64 N=atoll(argv[1]); int c=atoi(argv[2]);
  u64 W=(N>>6)+1; uint64_t *R=calloc(W,8); if(!R){puts("mem");return 1;}
  u64 T[100000]; int nt=0; for(u64 x=0;;x++){ u64 t=x*(x+1)*(x+2)/6; if(t>N) break; T[nt++]=t; }
  for(int i=0;i<nt;i++) for(int j=i;j<nt && T[i]+T[j]<=N;j++){ u64 s=T[i]+T[j]; for(int k=j;k<nt && s+T[k]<=N;k++){ u64 v=s+T[k]; R[v>>6]|=1ULL<<(v&63);} }
  u64 cnt=0, last=0;
  for(u64 n=0;n<=N;n++){ int ok=0; for(int w=0;w<nt && (u64)c*T[w]<=n;w++){ u64 r=n-(u64)c*T[w]; if(R[r>>6]>>(r&63)&1){ok=1;break;} }
    if(!ok){ cnt++; last=n; if(cnt<=60) printf("%llu ",n);} }
  printf("\nN=%llu c=%d failures=%llu largest=%llu\n",N,c,cnt,last); }
