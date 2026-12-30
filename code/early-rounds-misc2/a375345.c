#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef unsigned long long u64; typedef unsigned __int128 u128;
static u64 g(u64 a,u64 b){while(b){u64 t=a%b;a=b;b=t;}return a;}
static u64 mm(u64 a,u64 b,u64 m){return (u128)a*b%m;}
static u64 pw(u64 a,u64 e,u64 m){u64 r=1;a%=m;while(e){if(e&1)r=mm(r,a,m);a=mm(a,a,m);e>>=1;}return r;}
static int isp(u64 n){ if(n<2)return 0; static const u64 sp[]={2,3,5,7,11,13,17,19,23,29,31,37}; for(int i=0;i<12;i++){if(n%sp[i]==0)return n==sp[i];}
 u64 d=n-1;int s=0;while(!(d&1)){d>>=1;s++;} for(int i=0;i<12;i++){u64 x=pw(sp[i],d,n); if(x==1||x==n-1)continue; int ok=0; for(int r=1;r<s;r++){x=mm(x,x,n); if(x==n-1){ok=1;break;}} if(!ok)return 0;} return 1;}
int main(int argc,char**argv){ u64 lo=atoll(argv[1]),hi=atoll(argv[2]),step=atoll(argv[3]);
 for(u64 n=lo;n<=hi;n+=step){ u64 b=n; for(u64 m=1;m<=n-1;m++) b+=g(b,n-m);
   if(n<12) printf("a(%llu)=%llu\n",n,b);
   if(!isp(b)) printf("COMPOSITE n=%llu a=%llu\n",n,b); }
 printf("done %llu..%llu\n",lo,hi);}
