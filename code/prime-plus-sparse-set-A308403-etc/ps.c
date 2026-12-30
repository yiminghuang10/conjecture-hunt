// For each pair (a,b): find n in [3,N] not of form a^i + b^j + s(k), k>=1, s = A008347.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef uint64_t u64;
static u64 *B,*R; static u64 NW;
static void setb(u64 *X,u64 n){X[n>>6]|=1ULL<<(n&63);}
int main(int argc,char**argv){
  u64 N=strtoull(argv[1],0,10);
  NW=N/64+2;
  B=calloc(NW,8); R=malloc(NW*8);
  // segmented sieve of odd primes up to P = 2.3N
  u64 P=(u64)(2.3*(double)N)+1000;
  u64 sq=(u64)sqrt((double)P)+2;
  char *small=calloc(sq+1,1); // small[i]=1 composite
  u64 *sp=malloc(sizeof(u64)*sq); int ns=0;
  for(u64 i=2;i<=sq;i++){ if(!small[i]){ sp[ns++]=i; for(u64 j=i*i;j<=sq;j+=i) small[j]=1; } }
  long long s=0; u64 k=0, cnt=0;
  // k=1: p=2
  s=2; k=1; if(s<=N) setb(B,s), cnt++;
  const u64 SEG=1ULL<<24; char *seg=malloc(SEG);
  u64 maxs_recent=0;
  for(u64 lo=3; lo<=P; lo+=SEG){
    u64 hi=lo+SEG; if(hi>P+1) hi=P+1;
    memset(seg,0,hi-lo);
    for(int t=1;t<ns;t++){ u64 p=sp[t]; if(p*p>=hi) break;
      u64 st=(lo+p-1)/p*p; if(st<p*p) st=p*p;
      for(u64 j=st;j<hi;j+=p) seg[j-lo]=1; }
    for(u64 x=lo;x<hi;x++){ if(x%2==0) continue; if(seg[x-lo]) continue;
      // x prime
      s = (long long)x - s; k++;
      if(s>0 && (u64)s<=N){ setb(B,s); cnt++; }
    }
  }
  fprintf(stderr,"primes used k=%llu last s=%lld, set size %llu\n",(unsigned long long)k,s,(unsigned long long)cnt);
  int pairs[][2]={{6,3},{2,3},{2,4},{2,5},{2,6},{2,7},{2,8},{2,9},{2,10},{2,11},{2,12},{2,13},{2,14},{3,4},{3,5}};
  int np=sizeof(pairs)/sizeof(pairs[0]);
  if(argc>3){ np=0; for(int t=2;t+1<argc;t+=2){ pairs[np][0]=atoi(argv[t]); pairs[np][1]=atoi(argv[t+1]); np++; } }
  for(int pi=0;pi<np;pi++){
    u64 a=pairs[pi][0], b=pairs[pi][1];
    memset(R,0,NW*8);
    // distinct shifts
    u64 *sh=malloc(sizeof(u64)*4096); int nsh=0;
    for(u64 ai=1; ai<=N; ai*=a) for(u64 bj=1; ai+bj<=N; bj*=b){
      u64 v=ai+bj; int dup=0; for(int t=0;t<nsh;t++) if(sh[t]==v){dup=1;break;}
      if(!dup) sh[nsh++]=v; if(b==1) break; }
    for(int t=0;t<nsh;t++){
      u64 sft=sh[t], q=sft>>6, r=sft&63;
      #pragma omp parallel for schedule(static)
      for(u64 w=q; w<NW; w++){
        u64 v=B[w-q]<<r; if(r && w>q) v|=B[w-q-1]>>(64-r);
        R[w]|=v; }
    }
    // report zeros in [3,N]
    u64 nz=0;
    for(u64 n=3;n<=N;n++){ if(!((R[n>>6]>>(n&63))&1)){ if(nz<20) printf("pair {%llu,%llu}: n=%llu has NO representation\n",(unsigned long long)a,(unsigned long long)b,(unsigned long long)n); nz++; } }
    printf("pair {%llu,%llu}: shifts=%d, failures in [3,%llu] = %llu\n",(unsigned long long)a,(unsigned long long)b,nsh,(unsigned long long)N,(unsigned long long)nz);
    fflush(stdout); free(sh);
  }
  return 0;
}
