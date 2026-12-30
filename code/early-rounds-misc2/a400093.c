#include <stdio.h>
#include <stdlib.h>
typedef long double LD;
int main(int argc,char**argv){ long N=atol(argv[1]);
 LD*c=calloc(N+2,sizeof(LD)); c[0]=1; LD prev=0; int nt=0;
 LD *a=malloc(sizeof(LD)*(N+2));
 for(long n=1;n<=N;n++){
   LD v = (n<=3)? (LD)n : c[n];
   a[n]=v;
   if(n>=16 && !(v>a[n-1])) printf("FAIL n=%ld a(n)=%Le a(n-1)=%Le\n",n,v,a[n-1]);
   if(n<=30) printf("a(%ld)=%.0Lf\n",n,v);
   if(v<=N){ long t=(long)v; nt++; for(long s=N;s>=t;s--) c[s]+=c[s-t]; }
 }
 printf("terms<=N: %d\n",nt);
 for(long n=N-3;n<=N;n++) printf("ratio %ld %.10Lf\n",n,a[n]/a[n-1]);
}
