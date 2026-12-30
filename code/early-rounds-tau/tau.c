#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef __int128 i128;
#define MAXN 24
int n; unsigned adj[MAXN];
static long long *ind; // number of independent subsets of S

long long Lah[MAXN+1][MAXN+1];
void prt(i128 v){char b[64];int k=0;int neg=v<0;if(neg)v=-v;do{b[k++]='0'+(int)(v%10);v/=10;}while(v);if(neg)putchar('-');while(k)putchar(b[--k]);}
int parse(char*s){ n=s[0]-63; memset(adj,0,sizeof adj); int k=0; char*p=s+1; int bit=0; int x=0;
 for(int j=1;j<n;j++)for(int i=0;i<j;i++){ if(bit==0){x=*p++-63;bit=6;} bit--; if((x>>bit)&1){adj[i]|=1u<<j;adj[j]|=1u<<i;} } return n;}
int main(int argc,char**argv){
 for(int i=0;i<=MAXN;i++)for(int k=0;k<=MAXN;k++)Lah[i][k]=0;
 Lah[0][0]=1; for(int i=1;i<=MAXN;i++)for(int k=1;k<=i;k++) Lah[i][k]=Lah[i-1][k-1]+(long long)(i-1+k)*Lah[i-1][k];
 ind=malloc(sizeof(long long)<<MAXN);
 char line[256]; long long cnt=0,nonuni=0,nonlc=0,nonnewt=0,nonlcbar=0;
 while(fgets(line,256,stdin)){ line[strcspn(line,"\n")]=0; parse(line); cnt++;
  int N=1<<n;
  // independent set indicator then zeta
  // ind currently: indicator of independence? need correct: indicator(S) = indicator(R) && no edge v-R
  // a_k via partitions into k nonempty independent sets (min-element DP)
  static i128 g[1<<16][17];
  for(int k=0;k<=n;k++)g[0][k]=0; g[0][0]=1;
  // independent indicator: recompute
  static unsigned char isind[1<<16]; isind[0]=1;
  for(int S=1;S<N;S++){int v=__builtin_ctz(S);int R=S&~(1<<v); isind[S]=isind[R]&&!(adj[v]&R);}
  for(int S=1;S<N;S++){ for(int k=0;k<=n;k++)g[S][k]=0; int v=__builtin_ctz(S); int R=S&~(1<<v);
    for(int U=R;;U=(U-1)&R){ int T=U|(1<<v); if(isind[T]){ int Q=S&~T; for(int k=1;k<=n;k++) g[S][k]+=g[Q][k-1]; } if(U==0)break; } }
  i128 a[MAXN+1]; for(int k=0;k<=n;k++)a[k]=g[N-1][k];
  i128 c[MAXN+1];
  for(int k=0;k<=n;k++){ c[k]=0; for(int i=k;i<=n;i++){ i128 t=a[i]*(i128)Lah[i][k]; c[k]+= ((n-i)&1)? -t: t; } }
  // checks on c1..cn
  int bad=0;
  // unimodality
  int k=1; while(k<n && c[k+1]>=c[k])k++; while(k<n && c[k+1]<=c[k])k++; if(k<n){bad|=1;nonuni++;}
  for(int j=2;j<n;j++) if(c[j]*c[j]<c[j-1]*c[j+1]){bad|=2;nonlc++;break;}
  // Newton: tau/x has degree n-1 coefficients b_m=c_{m+1}, m=0..n-1; real-rooted => b_m^2 >= b_{m-1}b_{m+1}(1+1/m)(1+1/(n-1-m))
  int D=n-1; for(int m=1;m<D;m++){ i128 lhs=c[m+1]*c[m+1]*(i128)m*(D-m); i128 rhs=c[m]*c[m+2]*(i128)(m+1)*(D-m+1); if(lhs<rhs){bad|=4;nonnewt++;break;} }
  // augmented tau-bar log-concavity: cbar_j = j! c_j
  {i128 f[MAXN+2]; f[0]=1; for(int j=1;j<=n;j++)f[j]=f[j-1]*j;
   for(int j=2;j<n;j++){ i128 x=c[j]*f[j]; i128 y=c[j-1]*f[j-1]; i128 z=c[j+1]*f[j+1]; if(x*x<y*z){bad|=8;nonlcbar++;break;} } }
  if(bad || argc>1){ printf("%s %d ",line,bad); for(int j=1;j<=n;j++){prt(c[j]);putchar(j<n?',':'\n');} }
 }
 fprintf(stderr,"graphs %lld nonunimodal %lld nonLC %lld newtonfail %lld nonLCbar %lld\n",cnt,nonuni,nonlc,nonnewt,nonlcbar);
}
