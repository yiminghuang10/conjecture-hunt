#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef uint64_t u64; typedef unsigned __int128 u128;
static u64 mulmod(u64 a,u64 b,u64 m){return (u128)a*b%m;}
static u64 pw(u64 a,u64 e,u64 m){u64 r=1;a%=m;while(e){if(e&1)r=mulmod(r,a,m);a=mulmod(a,a,m);e>>=1;}return r;}
static int isp(u64 n){ if(n<2)return 0; static const u64 sp[]={2,3,5,7,11,13,17,19,23,29,31,37}; for(int i=0;i<12;i++){if(n%sp[i]==0)return n==sp[i];}
 u64 d=n-1;int s=0;while(!(d&1)){d>>=1;s++;} for(int i=0;i<12;i++){u64 x=pw(sp[i],d,n); if(x==1||x==n-1)continue; int ok=0; for(int r=1;r<s;r++){x=mulmod(x,x,n); if(x==n-1){ok=1;break;}} if(!ok)return 0;} return 1;}
static u64 lpf(u64 n){ if(n%2==0)return 2; for(u64 p=3;p*p<=n;p+=2) if(n%p==0) return p; return n;}
#define LIM 100000000ULL
int main(int argc,char**argv){ int which=atoi(argv[1]); u64 N=atoll(argv[2]); uint8_t*ok=calloc(LIM,1); ok[1]=1; u64 path[200000]; u64 mx=0;
 for(u64 n=2;n<=N;n++){ u64 x=n; int L=0, res=0;
  while(1){ if(x<LIM && ok[x]){res=1;break;}
    if(which==1){ if(isp(x)){res=1;break;} } // A384874 / A384698: reach prime
    if(which==2 && x==1){res=1;break;}
    for(int j=L-1;j>=0 && j>L-2000;j--) if(path[j]==x){res=2;break;} if(res)break;
    path[L++]=x; if(L>=200000){res=3;break;} if(x>mx)mx=x;
    if(x>(1ULL<<31) && which==2 && (x&1) && isp(x)){res=4;break;}
    if(x>(1ULL<<40) && which!=2){ res=4; break;}
    if(which==1){ if(x%2==0) x/=2; else { u64 p=lpf(x); x=x*p+1; } }       // A384874
    else if(which==3){ if(x%2==0) x=2*x+1; else x=x-lpf(x); if(isp(x)){ } }
    else { if(x%2==0) x/=2; else if(isp(x)) x=x*x-1; else x=x-lpf(x); } // A384713
  }
  if(res==1){ for(int j=0;j<L;j++) if(path[j]<LIM) ok[path[j]]=1; }
  else { printf("n=%llu res=%d x=%llu L=%d\n",(unsigned long long)n,res,(unsigned long long)x,L); fflush(stdout); for(int j=0;j<L;j++) if(path[j]<LIM) ok[path[j]]=1; }
 }
 printf("which=%d done N=%llu mx=%llu\n",which,(unsigned long long)N,(unsigned long long)mx);}
