#include <stdio.h>
#include <stdlib.h>
typedef unsigned long long u64;
static int isprime(u64 x){ if(x<2)return 0; for(u64 d=2;d*d<=x;d++) if(x%d==0) return 0; return 1;}
// full count of Toda primes of n (count up to 2)
static int toda(u64 n){ u64 m=4*n; int c=0;
  for(u64 d=1; d*d<=m; d++) if(m%d==0){ u64 ds[2]={d,m/d}; for(int t=0;t<(d*d==m?1:2);t++){ u64 dd=ds[t]; u64 p=dd+1; if(p>2 && isprime(p) && (m/dd)%p!=0){ c++; if(c>=2) return c; } } }
  return c; }
int main(int argc,char**argv){ u64 A=strtoull(argv[1],0,10),N=strtoull(argv[2],0,10); u64 surv=0;
 for(u64 n=A;n<=N;n++){ int miss=0;
   if(n%3) miss++; if(n%5) miss++; if(miss>=2) continue;
   if(n%3==0){ if(n%7) miss++; if(miss>=2) continue; if(n%13) miss++; if(miss>=2) continue; }
   if(n%5==0){ if(n%11) miss++; if(miss>=2) continue; }
   if(n%7==0){ if(n%29) miss++; if(miss>=2) continue; }
   if(n%4==0){ if(n%17) miss++; if(miss>=2) continue; }
   if(n%9==0){ if(n%19) miss++; if(miss>=2) continue; if(n%37) miss++; if(miss>=2) continue; }
   surv++;
   if(toda(n)<2) printf("COUNTEREX n=%llu toda=%d\n",n,toda(n));
 }
 fprintf(stderr,"[%llu,%llu] survivors %llu\n",A,N,surv);
}
