#include <stdio.h>
#include <stdlib.h>
typedef unsigned __int128 u128;
int n,N; int nb[128][3];
static int closure_full(u128 S){
  u128 full=(N==128)?~(u128)0:(((u128)1<<N)-1);
  int changed=1;
  while(changed){ changed=0;
    for(int x=0;x<N;x++) if((S>>x)&1){
      int w=-1,c=0; for(int k=0;k<3;k++){int y=nb[x][k]; if(!((S>>y)&1)){c++; w=y;}}
      if(c==1){ S|=(u128)1<<w; changed=1; } }
  }
  return S==full;
}
int main(int argc,char**argv){
  n=atoi(argv[1]); int k=atoi(argv[2]); int K=argc>3?atoi(argv[3]):3; N=2*n;
  for(int i=0;i<n;i++){ nb[i][0]=(i+1)%n; nb[i][1]=(i+n-1)%n; nb[i][2]=n+i;
    nb[n+i][0]=i; nb[n+i][1]=n+(i+K)%n; nb[n+i][2]=n+(i+n-K)%n; }
  long long found=0, tested=0;
  // sets containing vertex r0 (u0 or v0) as first element, others > r0 index-wise among remaining with u0 excluded when r0=v0
  for(int first=0; first<2; first++){
    int r0= first==0?0:n;
    // candidates list
    int cand[128],nc=0; for(int x=0;x<N;x++){ if(x==r0) continue; if(first==1 && x==0) continue; cand[nc++]=x; }
    int m=k-1; 
    #pragma omp parallel for schedule(dynamic) reduction(+:found,tested)
    for(int a=0;a<nc;a++){
      int idx[16]; idx[0]=a;
      // enumerate combos of size m with first index a
      int t=1; idx[1]=a; 
      // iterative combination generation for remaining m-1 elements from cand[a+1..]
      int mm=m-1;
      if(mm==0){ u128 S=((u128)1<<r0)|((u128)1<<cand[a]); tested++; if(closure_full(S)){found++;} continue; }
      int c[16]; for(int i=0;i<mm;i++) c[i]=a+1+i;
      while(1){
        if(c[mm-1]>=nc) break;
        u128 S=((u128)1<<r0)|((u128)1<<cand[a]); for(int i=0;i<mm;i++) S|=(u128)1<<cand[c[i]];
        tested++;
        if(closure_full(S)){ found++;
          #pragma omp critical
          { if(found<=3){ printf("n=%d forcing set:",n); for(int x=0;x<N;x++) if((S>>x)&1) printf(" %c%d",x<n?'u':'v',x%n); printf("\n"); } } }
        int i=mm-1; c[i]++;
        while(i>0 && c[i]>nc-(mm-i)){ i--; c[i]++; }
        if(c[0]>nc-mm) break;
        for(int j=i+1;j<mm;j++) c[j]=c[j-1]+1;
      }
    }
  }
  printf("n=%d k=%d K=%d tested=%lld forcing=%lld\n",n,k,K,tested,found);
  return 0;
}
