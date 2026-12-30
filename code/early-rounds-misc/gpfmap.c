#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef unsigned __int128 u128; typedef uint64_t u64;
static u64 mulmod(u64 a,u64 b,u64 m){return (u128)a*b%m;}
static u64 powmod(u64 a,u64 e,u64 m){u64 r=1;a%=m;while(e){if(e&1)r=mulmod(r,a,m);a=mulmod(a,a,m);e>>=1;}return r;}
static int isprime(u64 n){ if(n<2)return 0; static const u64 sp[]={2,3,5,7,11,13,17,19,23,29,31,37}; for(int i=0;i<12;i++){if(n%sp[i]==0)return n==sp[i];}
 u64 d=n-1;int s=0;while(!(d&1)){d>>=1;s++;} for(int i=0;i<12;i++){u64 x=powmod(sp[i],d,n); if(x==1||x==n-1)continue; int ok=0; for(int r=1;r<s;r++){x=mulmod(x,x,n); if(x==n-1){ok=1;break;}} if(!ok)return 0;} return 1;}
static u64 gcd(u64 a,u64 b){while(b){u64 t=a%b;a=b;b=t;}return a;}
static u64 rho(u64 n){ if(n%2==0)return 2; for(u64 c=1;;c++){ u64 x=2,y=2,d=1,q=1; int it=0; while(d==1){ x=(mulmod(x,x,n)+c)%n; y=(mulmod(y,y,n)+c)%n; y=(mulmod(y,y,n)+c)%n; u64 df=x>y?x-y:y-x; q=mulmod(q,df,n); if(++it%64==0){d=gcd(q,n); if(d==n){d=1; break;}} } if(d==1){ // fallback step-by-step
      x=2;y=2;d=1; while(d==1){ x=(mulmod(x,x,n)+c)%n; y=(mulmod(y,y,n)+c)%n; y=(mulmod(y,y,n)+c)%n; d=gcd(x>y?x-y:y-x,n);} }
   if(d!=n && d!=1) return d; } }
static u64 gpf(u64 n){ u64 best=1; for(u64 p=2;p<1000 && p*p<=n;p++){ while(n%p==0){best=p;n/=p;} } if(n==1) return best; if(isprime(n)) return n>best?n:best;
  u64 st[128]; int sp=0; st[sp++]=n; while(sp){ u64 m=st[--sp]; if(m==1)continue; if(isprime(m)){ if(m>best)best=m; continue;} u64 d=rho(m); st[sp++]=d; st[sp++]=m/d; } return best; }
#define LIM 200000000ULL
int main(int argc,char**argv){ u64 k=atoll(argv[1]); u64 N=atoll(argv[2]); int nt=argc-3; u64 T[8]; for(int i=0;i<nt;i++)T[i]=atoll(argv[3+i]);
 uint8_t*st=calloc(LIM,1); // 0 unknown, 1 reaches target, 2 in progress
 for(int i=0;i<nt;i++) st[T[i]]=1;
 u64 path[100000]; u64 maxv=0;
 for(u64 n=1;n<=N;n++){ u64 x=n; int L=0; int res=0;
   while(1){ if(x<LIM){ if(st[x]==1){res=1;break;} if(st[x]==2){res=2;break;} st[x]=2; }
     else { for(int j=0;j<L;j++) if(path[j]==x){res=2;break;} if(res) break; }
     path[L++]=x; if(L>=100000){res=3;break;} if(x>maxv)maxv=x;
     if(x > (u64)9e17/k){res=4;break;}
     x=gpf(k*x+1); }
   if(res==1){ for(int j=0;j<L;j++) if(path[j]<LIM) st[path[j]]=1; }
   else { printf("k=%llu start n=%llu res=%d last=%llu len=%d\n",(unsigned long long)k,(unsigned long long)n,res,(unsigned long long)x,L); // print cycle
       if(res==2){ int j0=-1; for(int j=0;j<L;j++) if(path[j]==x){j0=j;break;} if(j0>=0){printf(" cycle:"); for(int j=j0;j<L && j<j0+60;j++) printf(" %llu",(unsigned long long)path[j]); printf("\n");} else printf(" (merged into earlier non-target)\n"); }
       for(int j=0;j<L;j++) if(path[j]<LIM) st[path[j]]=1; // avoid reprint
       fflush(stdout); }
 }
 printf("k=%llu done N=%llu maxv=%llu\n",(unsigned long long)k,(unsigned long long)N,(unsigned long long)maxv);
}
