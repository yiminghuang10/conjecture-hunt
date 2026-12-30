// exact covers of {1..N} (N<=64) by given n-sets; then orthogonal covers; then diagonals.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64;
int n,N,K; u64 *S; int **byel; int *nby;
u64 FULL;
long ncov=0; u64 cov[100000][12]; int MAXC=100000;
u64 cur[12];
void rec(u64 used,int d){
  if(used==FULL){ if(ncov<MAXC){ memcpy(cov[ncov],cur,sizeof(cur)); } ncov++; return; }
  // pick uncovered element with fewest options
  int best=-1,bc=1<<30;
  for(int e=0;e<N;e++) if(!(used>>e&1)){ int c=0; for(int t=0;t<nby[e];t++) if(!(S[byel[e][t]]&used)) c++; if(c<bc){bc=c;best=e;} if(c==0) return; }
  for(int t=0;t<nby[best];t++){ u64 m=S[byel[best][t]]; if(m&used) continue; cur[d]=m; rec(used|m,d+1); }
}
int main(int argc,char**argv){ n=atoi(argv[1]); N=n*n; char fn[64]; sprintf(fn,"lines%d.txt",n); FILE*f=fopen(fn,"r"); fscanf(f,"%d",&K);
 S=malloc(sizeof(u64)*K); for(int i=0;i<K;i++){ u64 m=0; for(int j=0;j<n;j++){int v; fscanf(f,"%d",&v); m|=1ULL<<(v-1);} S[i]=m; }
 FULL=(N==64)?~0ULL:((1ULL<<N)-1);
 byel=malloc(sizeof(int*)*N); nby=calloc(N,sizeof(int)); for(int e=0;e<N;e++){ byel[e]=malloc(sizeof(int)*K); for(int i=0;i<K;i++) if(S[i]>>e&1) byel[e][nby[e]++]=i; }
 rec(0,0); printf("n=%d lines=%d exact covers=%ld\n",n,K,ncov); fflush(stdout);
 long stored = ncov<MAXC?ncov:MAXC;
 // orthogonal pairs: covers R,C with popcount(r&c)==1 for all
 long np=0;
 for(long a=0;a<stored;a++) for(long b=0;b<stored;b++){ int ok=1; for(int i=0;i<n&&ok;i++) for(int j=0;j<n&&ok;j++) if(__builtin_popcountll(cov[a][i]&cov[b][j])!=1) ok=0;
    if(ok){ np++; printf("ORTHO %ld %ld\n",a,b); fflush(stdout);
      // diagonal search: cell[i][j]
      int cell[12][12]; for(int i=0;i<n;i++)for(int j=0;j<n;j++) cell[i][j]=__builtin_ctzll(cov[a][i]&cov[b][j]);
      // check line set membership via hash: simple linear search over S (K small)
      // permutations of rows rp and cols cp: brute force via Heap's? use recursion over positions
      int rp[12],cp[12],ur=0,uc=0; long found=0;
      // recursive lambda substitute
      #define ISLINE(m) ({int _r=0; for(int _k=0;_k<K;_k++) if(S[_k]==(m)){_r=1;break;} _r;})
      int pos=0; 
      // iterative brute: n<=8 -> 8!*8! too big; prune by building d1 and d2 partially requiring Sidon-compatible subsets of some line
      // Simple approach: enumerate rp (n!), and for d1 we need set {cell[rp[i]][cp[i]]}; enumerate cp by DFS with pruning: partial d1, d2 must be subset of some line.
      void dfs(int i,int usedc,u64 d1,u64 d2){
        if(i==n){ if(ISLINE(d1)&&ISLINE(d2)){ found++; printf("FOUND square:\n"); for(int r=0;r<n;r++){ for(int c=0;c<n;c++) printf("%3d",cell[rp[r]][cp[c]]+1); printf("\n"); } fflush(stdout); exit(0);} return; }
        for(int c=0;c<n;c++) if(!(usedc>>c&1)){ cp[i]=c; dfs(i+1,usedc|1<<c,d1|1ULL<<cell[rp[i]][c],d2); }
      }
      // d2 uses cp[n-1-i] -> handle by final check: compute d2 at the end
      void dfs2(int i,int usedc){
        if(i==n){ u64 d1=0,d2=0; for(int k=0;k<n;k++){ d1|=1ULL<<cell[rp[k]][cp[k]]; d2|=1ULL<<cell[rp[k]][cp[n-1-k]]; } if(ISLINE(d1)&&ISLINE(d2)){ printf("FOUND square:\n"); for(int r=0;r<n;r++){ for(int c=0;c<n;c++) printf("%3d",cell[rp[r]][cp[c]]+1); printf("\n"); } fflush(stdout); exit(0);} return; }
        for(int c=0;c<n;c++) if(!(usedc>>c&1)){ cp[i]=c; dfs2(i+1,usedc|1<<c); }
      }
      // enumerate rp with rp[0]=0 (WLOG? no) - full
      void dfsr(int i,int usedr){ if(i==n){ dfs2(0,0); return;} for(int r=0;r<n;r++) if(!(usedr>>r&1)){ rp[i]=r; dfsr(i+1,usedr|1<<r);} }
      if(n<=7) dfsr(0,0); else printf("skip diag brute for n=%d\n",n);
    } }
 printf("orthogonal pairs=%ld\n",np);
}
