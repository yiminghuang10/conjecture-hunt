// A401001: k such that digit sum of k in base b is not prime for all 2<=b<=floor(sqrt(k)).
#include <stdio.h>
#include <stdlib.h>
int main(int c,char**v){ long N=atol(v[1]); static char isp[100000]; 
 for(int i=2;i<100000;i++) isp[i]=1; for(int i=2;i*i<100000;i++) if(isp[i]) for(int j=i*i;j<100000;j+=i) isp[j]=0;
 long cnt=0;
 #pragma omp parallel for schedule(dynamic,4096) reduction(+:cnt)
 for(long k=4;k<=N;k++){ long b=2; int ok=1;
   for(b=2;b*b<=k;b++){ long s=0,t=k; while(t){s+=t%b;t/=b;} if(isp[s]){ok=0;break;} }
   if(ok){ cnt++;
     #pragma omp critical
     printf("%ld\n",k); }
 }
 fprintf(stderr,"N=%ld terms=%ld\n",N,cnt);
}
