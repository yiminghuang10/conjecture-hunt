#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef unsigned long long u64; typedef unsigned __int128 u128;
static u64 pw(u64 a,u64 e,u64 m){u64 r=1;a%=m;while(e){if(e&1)r=(u128)r*a%m;a=(u128)a*a%m;e>>=1;}return r;}
uint32_t *spf;
u64 ord2(u64 p){ u64 d=p-1; u64 x=d; while(x>1){ u64 q=spf[x]; while(x%q==0) x/=q; while(d%q==0 && pw(2,d/q,p)==1) d/=q; } return d; }
long double det(int k, long double *A){ long double D=1; for(int c=0;c<k;c++){ int piv=-1; long double best=0; for(int r=c;r<k;r++){ long double v=A[r*k+c]<0?-A[r*k+c]:A[r*k+c]; if(v>best){best=v;piv=r;} } if(piv<0||best<1e-12) return 0; if(piv!=c){ for(int t=0;t<k;t++){long double tmp=A[c*k+t];A[c*k+t]=A[piv*k+t];A[piv*k+t]=tmp;} D=-D;} D*=A[c*k+c]; for(int r=c+1;r<k;r++){ long double f=A[r*k+c]/A[c*k+c]; if(f!=0) for(int t=c;t<k;t++) A[r*k+t]-=f*A[c*k+t]; } } return D; }
int main(int argc,char**argv){ u64 N=atoll(argv[1]);
 spf=calloc(N+1,4); for(u64 i=2;i<=N;i++) if(!spf[i]){ for(u64 j=i;j<=N;j+=i) if(!spf[j]) spf[j]=i; }
 u64 *P=malloc(sizeof(u64)*(N/10+1000)); u64 np=0; for(u64 i=2;i<=N;i++) if(spf[i]==i) P[np++]=i;
 fprintf(stderr,"primes %llu\n",np);
 u64 off=0; int maxoff=0; long nonid=0;
 int *ix=malloc(sizeof(int)*100000); int ei[200000],ej[200000];
 for(u64 n=2; off+n<=np; off+=n, n++){
   if(n<3) continue;
   u64 lo=P[off], hi=P[off+n-1]; int ne=0;
   for(u64 j=0;j<n;j++){ u64 pj=P[off+j]; if(pj==2) continue; u64 d=ord2(pj);
      // multiples m*d with lo-1 <= m*d <= hi-1
      u64 m0=(lo-1+d-1)/d; for(u64 v=m0*d; v<=hi-1; v+=d){ u64 pi=v+1; if(pi==pj) continue; if(pi<=N && spf[pi]==pi){ // find index i
          u64 a=off,b=off+n-1; while(a<b){u64 mid=(a+b)/2; if(P[mid]<pi)a=mid+1; else b=mid;} if(P[a]==pi){ ei[ne]=a-off; ej[ne]=j; ne++; } } } }
   if(ne==0) continue; nonid++;
   // involved indices
   int k=0; int map[4096]; static int pos[1<<20]; 
   for(int t=0;t<ne;t++){ int u[2]={ei[t],ej[t]}; for(int s=0;s<2;s++){ int f=-1; for(int q=0;q<k;q++) if(map[q]==u[s]) f=q; if(f<0){ map[k++]=u[s]; } } }
   long double *A=calloc(k*k,sizeof(long double)); for(int q=0;q<k;q++) A[q*k+q]=1;
   for(int t=0;t<ne;t++){ int a=-1,b=-1; for(int q=0;q<k;q++){ if(map[q]==ei[t])a=q; if(map[q]==ej[t])b=q;} A[a*k+b]=1; }
   long double D=det(k,A); free(A);
   if(D<0.5||D>1.5) { printf("n=%llu block %llu..%llu det=%.3Lf entries=%d :",n,lo,hi,D,ne); for(int t=0;t<ne&&t<10;t++) printf(" (%llu|2^(%llu-1)-1)",P[off+ej[t]],P[off+ei[t]]); printf("\n"); fflush(stdout);}
 }
 fprintf(stderr,"done; blocks with off-diagonal entries: %ld, last n=%llu\n",nonid,0ULL);
}
