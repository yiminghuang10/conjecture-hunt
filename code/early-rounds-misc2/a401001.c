#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
int main(int argc,char**argv){ long N=atol(argv[1]), lo=atol(argv[2]);
 int M=20000; char*isp=calloc(M+1,1); for(int i=2;i<=M;i++) isp[i]=1; for(int i=2;i*i<=M;i++) if(isp[i]) for(int j=i*i;j<=M;j+=i) isp[j]=0;
 long cnt=0;
 for(long k=lo;k<=N;k++){ long B=(long)sqrtl((long double)k); while((B+1)*(B+1)<=k)B++; while(B*B>k)B--;
   int found=0;
   for(long b=2;b<=B;b++){ long x=k,s=0; while(x){s+=x%b;x/=b;} if(s<=M && isp[s]){found=1;break;} }
   if(!found && B>=2){ printf("%ld\n",k); cnt++; }
 }
 fprintf(stderr,"done %ld %ld cnt=%ld\n",lo,N,cnt);}
