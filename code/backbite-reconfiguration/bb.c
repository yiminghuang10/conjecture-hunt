#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64; typedef unsigned int u32;
int n; u32 adj[32];
static u64 *paths; static size_t np, cap;
static int cur[32]; static u32 used;
static u64 enc(int *p){ u64 a=0,b=0; for(int i=0;i<n;i++){ a=(a<<4)|p[i]; b=(b<<4)|p[n-1-i]; } return a<b?a:b; }
static void push(u64 c){ if(np==cap){cap=cap?cap*2:1<<16; paths=realloc(paths,cap*8);} paths[np++]=c; }
static void dfs(int d){
  if(d==n){ if(cur[0]<cur[n-1]) push(enc(cur)); return; }
  u32 c=adj[cur[d-1]]&~used;
  for(;c;c&=c-1){ int v=__builtin_ctz(c); cur[d]=v; used|=1u<<v; dfs(d+1); used&=~(1u<<v); }
}
static int sqdfs(int d){ // squared Hamiltonian path search
  if(d==n) return 1;
  u32 c=adj[cur[d-1]]&~used; if(d>=2) c&=adj[cur[d-2]];
  for(;c;c&=c-1){ int v=__builtin_ctz(c); cur[d]=v; used|=1u<<v; if(sqdfs(d+1)) {used&=~(1u<<v); return 1;} used&=~(1u<<v); }
  return 0;
}
static int cmp(const void*a,const void*b){ u64 x=*(u64*)a,y=*(u64*)b; return x<y?-1:x>y; }
static long find(u64 c){ long lo=0,hi=np-1; while(lo<=hi){ long m=(lo+hi)/2; if(paths[m]==c) return m; if(paths[m]<c) lo=m+1; else hi=m-1;} return -1; }
static void dec(u64 c,int*p){ for(int i=n-1;i>=0;i--){ p[i]=c&15; c>>=4; } }
int main(int argc,char**argv){
  char line[256]; long long ng=0, skipped=0, nohp=0, disc=0, checked=0;
  while(fgets(line,sizeof line,stdin)){
    char *p=line; if(*p=='>') continue; n=p[0]-63; p++;
    memset(adj,0,sizeof adj); int bit=0;
    for(int j=1;j<n;j++) for(int i=0;i<j;i++){ int byte=bit/6, off=5-bit%6; if(((p[byte]-63)>>off)&1){adj[i]|=1u<<j; adj[j]|=1u<<i;} bit++; }
    ng++;
    int has=0; for(int s=0;s<n && !has;s++){ cur[0]=s; used=1u<<s; has=sqdfs(1); }
    if(has){ skipped++; continue; }
    np=0; for(int s=0;s<n;s++){ cur[0]=s; used=1u<<s; dfs(1); }
    if(np==0){ nohp++; continue; }
    checked++;
    qsort(paths,np,8,cmp);
    char *vis=calloc(np,1); long *q=malloc(np*sizeof(long)); long qh=0,qt=0; vis[0]=1; q[qt++]=0; long nv=1;
    while(qh<qt){ long id=q[qh++]; int P[32],Q[32]; dec(paths[id],P);
      for(int side=0;side<2;side++){
        int W[32]; for(int i=0;i<n;i++) W[i]= side? P[n-1-i]:P[i];
        // backbite at W[0]: choose k>=2 (0-based) with W[0]~W[k]; result: W[k-1..0], W[k..n-1]
        for(int k=2;k<n;k++) if((adj[W[0]]>>W[k])&1){
          int t=0; for(int i=k-1;i>=0;i--) Q[t++]=W[i]; for(int i=k;i<n;i++) Q[t++]=W[i];
          long j=find(enc(Q)); if(j<0){fprintf(stderr,"bug\n"); exit(1);} if(!vis[j]){vis[j]=1; nv++; q[qt++]=j;} }
      }
    }
    if(nv<np){ disc++; if(disc<=10) printf("DISCONNECTED n=%d paths=%zu reached=%ld g6=%s",n,np,nv,line); fflush(stdout); }
    free(vis); free(q);
  }
  printf("graphs=%lld with_sqpath=%lld no_hampath=%lld checked=%lld disconnected=%lld\n",ng,skipped,nohp,checked,disc);
}
