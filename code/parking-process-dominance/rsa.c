#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned int u32;
int n; u32 adj[32], cl[32];
#define MAXN 22
static long double *memo; static unsigned char *seen; static int K;
// memo[S*K + k] = P(final additional count = k | available S)
static long double* seqd(u32 S){
  if(seen[S]) return memo+(size_t)S*K;
  long double *r=memo+(size_t)S*K; for(int k=0;k<K;k++) r[k]=0;
  if(S==0){ r[0]=1; seen[S]=1; return r; }
  int c=__builtin_popcount(S);
  for(u32 T=S;T;T&=T-1){ int v=__builtin_ctz(T); long double *q=seqd(S&~cl[v]); for(int k=0;k+1<K;k++) r[k+1]+=q[k]; }
  for(int k=0;k<K;k++) r[k]/=c;
  seen[S]=1; return r;
}
static long long cnt[40];
static void mis(u32 I, u32 cand, u32 excl){ // enumerate maximal independent sets (Bron-Kerbosch on complement)
  if(!cand && !excl){ cnt[__builtin_popcount(I)]++; return; }
  if(!cand) return;
  // pivot
  u32 P=cand|excl; int u=__builtin_ctz(P);
  // iterate v in cand not "adjacent in complement" to u... complement-BK: neighbors in complement graph = non-adjacent vertices
  u32 nonadj_u = ~(adj[u]|(1u<<u));
  u32 iter = cand & ~nonadj_u; // vertices in cand adjacent (in G) to u, or u itself
  for(;iter;iter&=iter-1){ int v=__builtin_ctz(iter); u32 nv=~(adj[v]|(1u<<v)); 
    mis(I|(1u<<v), cand&nv, excl&nv); cand&=~(1u<<v); excl|=(1u<<v); }
}
int main(int argc,char**argv){
  char line[256]; long long ng=0, viol=0; int maxn=MAXN;
  memo=malloc(sizeof(long double)*((size_t)1<<maxn)*12); seen=malloc((size_t)1<<maxn);
  while(fgets(line,sizeof line,stdin)){
    char *p=line; if(*p=='>') continue; n=p[0]-63; p++;
    memset(adj,0,sizeof adj); int bit=0; 
    for(int j=1;j<n;j++) for(int i=0;i<j;i++){ int byte=bit/6, off=5-bit%6; if(((p[byte]-63)>>off)&1){adj[i]|=1u<<j; adj[j]|=1u<<i;} bit++; }
    for(int v=0;v<n;v++) cl[v]=adj[v]|(1u<<v);
    K=n/1+2; if(K>12) K=12; // max independent set size <= n; for Delta<=3 graphs with n<=22 MIS size <= 11 -> K=12 ok? use n/2+2 bound below
    K=(n+1)/1; if(K>12) K=12;
    memset(seen,0,(size_t)1<<n);
    u32 full=(n==32)?~0u:((1u<<n)-1);
    long double *s=seqd(full);
    memset(cnt,0,sizeof cnt); mis(0,full,0);
    long long tot=0; for(int k=0;k<=n;k++) tot+=cnt[k];
    long double cs=0, ct=0; int bad=0; long double worst=0;
    for(int k=0;k<K;k++){ cs+=s[k]; ct+=(long double)cnt[k]/tot; if(cs>ct+1e-12L){ bad=1; if(cs-ct>worst) worst=cs-ct; } }
    ng++;
    if(bad){ viol++; if(viol<=20){ printf("VIOLATION n=%d %s worst=%.3Le seq:",n,line,(long double)worst); }
      }
  }
  printf("graphs=%lld violations=%lld\n",ng,viol);
  return 0;
}
