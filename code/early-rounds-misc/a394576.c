#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
int main(int c,char**v){ uint64_t N=atoll(v[1]); uint64_t B=5*N; uint8_t*f=calloc(B/8+1,1);
 uint64_t a0=1,a1=2,t; uint64_t n=2; 
 // track d(n) = floor((4n-1)/3)-a(n); detect blocks where d==0
 uint64_t blockStart=1; int inblock=1; int k=1; uint64_t gapstart=0; uint64_t ones=0; uint64_t pow9[20]; pow9[0]=1; for(int i=1;i<20;i++)pow9[i]=pow9[i-1]*9;
 // n=1,2: d(1)=1-1=0, d(2)=2-2=0
 uint64_t prev=2;
 for(n=3;n<=N;n++){ t=prev+1; while(f[t>>3]>>(t&7)&1) t++; uint64_t s=a0+a1+t; if(s<B) f[s>>3]|=1<<(s&7); else {printf("overflow\n");return 1;}
   a0=a1; a1=t; prev=t;
   int64_t d=(int64_t)((4*n-1)/3)-(int64_t)t;
   if(d<0||d>1){printf("CONJ1/3 FAIL n=%llu a=%llu d=%lld\n",(unsigned long long)n,(unsigned long long)t,(long long)d); return 0;}
   if(inblock && d!=0){ uint64_t E=n-1; uint64_t L=E-blockStart+1; uint64_t pS=(7*pow9[k-1]+1)/8, pE=(15*pow9[k-1]+9)/8;
       printf("block k=%d [%llu..%llu] L=%llu pred [%llu..%llu] L=%llu %s\n",k,(unsigned long long)blockStart,(unsigned long long)E,(unsigned long long)L,(unsigned long long)pS,(unsigned long long)pE,(unsigned long long)(pow9[k-1]+2),(blockStart==pS&&E==pE)?"OK":"MISMATCH"); fflush(stdout);
       inblock=0; gapstart=n; ones=0; }
   if(!inblock){ if(d==1) ones++; }
   if(!inblock && d==0){ // check if block starts: need long run; we define block start at first d==0 after gap that continues... handle: zeros inside gap exist (patterns X=(1,0,0)). so block start = position where predicted
   }
   if(!inblock){ uint64_t pS=(7*pow9[k]+1)/8; if(n==pS){ if(d!=0) printf("pred block start n=%llu but d=1\n",(unsigned long long)n); 
       printf("  gap k=%d len=%llu pred %llu ones(before n)=%llu pred %llu\n",k+1,(unsigned long long)(n-gapstart),(unsigned long long)(6*pow9[k-1]-2),(unsigned long long)(ones-(d==1)),(unsigned long long)(3*pow9[k-1]));
       inblock=1; k++; blockStart=n; } }
 }
 printf("done n=%llu k=%d inblock=%d\n",(unsigned long long)N,k,inblock);
}
