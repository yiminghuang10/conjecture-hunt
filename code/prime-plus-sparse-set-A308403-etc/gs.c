// Generic "prime + sparse sumset" covering check via bitset shifts.
// usage: gs N mode
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef uint64_t u64;
static u64 *B,*R; static u64 NW,N;
static inline int getb(u64*X,u64 n){return (X[n>>6]>>(n&63))&1;}
static inline void setb(u64*X,u64 n){X[n>>6]|=1ULL<<(n&63);}
static void sieve(){ // B: odd primes <= N
  u64 sq=(u64)sqrt((double)N)+2; char*sm=calloc(sq+1,1); u64*sp=malloc(8*sq); int ns=0;
  for(u64 i=2;i<=sq;i++) if(!sm[i]){sp[ns++]=i; for(u64 j=i*i;j<=sq;j+=i) sm[j]=1;}
  const u64 SEG=1ULL<<25; // odd numbers lo+2i
  #pragma omp parallel
  { char*seg=malloc(SEG);
    #pragma omp for schedule(dynamic)
    for(u64 blk=0; blk< (N/2)/SEG+1; blk++){
      u64 lo=1+2*blk*SEG; if(lo>N) continue; u64 cnt=SEG; if(lo+2*(cnt-1)>N) cnt=(N-lo)/2+1;
      memset(seg,0,cnt);
      for(int t=1;t<ns;t++){u64 p=sp[t]; if(p*p>lo+2*(cnt-1)) break;
        u64 st=(lo+p-1)/p*p; if(st<p*p) st=p*p; if(st%2==0) st+=p;
        for(u64 j=st;j<=lo+2*(cnt-1);j+=2*p) seg[(j-lo)/2]=1;}
      for(u64 i=0;i<cnt;i++){u64 x=lo+2*i; if(x>1 && !seg[i]){
        #pragma omp atomic
        B[x>>6]|=1ULL<<(x&63);} }
    } free(seg);}
}
static u64 sh[200000]; static int nsh;
static void add(u64 v){ if(v>N) return; for(int i=0;i<nsh;i++) if(sh[i]==v) return; sh[nsh++]=v; }
static u64 F[100],L[100]; static int nF,nL;
static int issqf(u64 v){ for(u64 p=2;p*p<=v;p++){ if(v%(p*p)==0) return 0; } return 1; }
int main(int argc,char**argv){
  N=strtoull(argv[1],0,10); int mode=atoi(argv[2]);
  NW=N/64+2; B=calloc(NW,8); R=calloc(NW,8);
  F[0]=0;F[1]=1; for(nF=2;nF<95;nF++){F[nF]=F[nF-1]+F[nF-2]; if(F[nF]>4*N) break;}
  L[0]=2;L[1]=1; for(nL=2;nL<95;nL++){L[nL]=L[nL-1]+L[nL-2]; if(L[nL]>4*N) break;}
  int any_prime=0; u64 n0=5; int parity=0; // parity: 0 all, 1 odd n only, 2 even n only
  const char*name="";
  if(mode==1){ name="A154258 p+F_s+F_t^2 (s,t>1, one odd)"; for(int s=2;s<nF;s++) for(int t=2;t<nF;t++){ if(F[t]>2000000000ULL) break; u64 a=F[s],b=F[t]*F[t]; if(b>N) break; if((a&1)||(F[t]&1)) add(a+b);} n0=5; }
  if(mode==2){ name="A154285 p+L_s+L_t (one odd)"; for(int s=0;s<nL;s++) for(int t=0;t<nL;t++){ if((L[s]&1)||(L[t]&1)) add(L[s]+L[t]);} n0=5; }
  if(mode==3){ name="A154285(k=2) p+L_s+L_t^2 (one odd)"; for(int s=0;s<nL;s++) for(int t=0;t<nL;t++){ if(L[t]>2000000000ULL) break; u64 b=L[t]*L[t]; if(b>N) break; if((L[s]&1)||(L[t]&1)) add(L[s]+b);} n0=5; }
  if(mode==4){ name="A154285(k=3) p+L_s+L_t^3 (one odd)"; for(int s=0;s<nL;s++) for(int t=0;t<nL;t++){ if(L[t]>3000000ULL) break; u64 b=L[t]*L[t]*L[t]; if(b>N) break; if((L[s]&1)||(L[t]&1)) add(L[s]+b);} n0=5; }
  if(mode==5){ name="A155114(ii) p+2F_s+F_t^2 (positive Fib)"; for(int s=2;s<nF;s++) for(int t=2;t<nF;t++){ if(F[t]>2000000000ULL) break; u64 b=F[t]*F[t]; if(b>N) break; add(2*F[s]+b);} n0=8; }
  if(mode==6){ name="A303702 2n=p+2^k+3^m (p prime)"; any_prime=1; for(u64 a=1;a<=N;a*=2) for(u64 b=1;a+b<=N;b*=3) add(a+b); n0=4; parity=2; }
  if(mode==7){ name="A303934 2n=p+2^k+5^m, 2^k+5^m squarefree"; any_prime=1; for(u64 a=1;a<=N;a*=2) for(u64 b=1;a+b<=N;b*=5) if(issqf(a+b)) add(a+b); n0=4; parity=2; }
  if(mode==8){ name="A303998 2n+1=p+2^k+C(2m,m), k,m>=1"; any_prime=1; u64 c=2; for(int m=1;c<=N;m++){ for(u64 a=2;a+c<=N;a*=2) add(a+c); c=c*(4*m+2)/(m+1);} n0=7; parity=1; }
  if(mode==9){ name="A316141 n=p+F(k)L(m), k>1,m>0"; for(int k=2;k<nF;k++) for(int m=1;m<nL;m++){ if(F[k]>N) break; if(L[m]>N/F[k]+1) break; u64 v=F[k]*L[m]; add(v);} n0=4; }
  if(mode==10){ name="A154417 p+F_s+F_{3t}/2, s,t>0"; for(int s=1;s<nF;s++) for(int t=1;3*t<nF;t++) add(F[s]+F[3*t]/2); n0=5; }
  if(mode==11){ name="A155904 2n-1=p+2^x+5*2^y, x,y>=1"; for(u64 a=2;a<=N;a*=2) for(u64 b=10;a+b<=N;b*=2) add(a+b); n0=15; parity=1; }
  if(mode==12){ name="A155860 2n-1=p+2^x+3*2^y, x,y>=1"; for(u64 a=2;a<=N;a*=2) for(u64 b=6;a+b<=N;b*=2) add(a+b); n0=11; parity=1; }
  if(mode==13){ name="control odd n=p+2^x"; for(u64 a=2;a<=N;a*=2) add(a); n0=3; parity=1; }
  fprintf(stderr,"%s: %d shifts\n",name,nsh);
  sieve();
  fprintf(stderr,"sieve done\n");
  for(int t=0;t<nsh;t++){
    u64 sft=sh[t], q=sft>>6, r=sft&63;
    #pragma omp parallel for schedule(static)
    for(u64 w=q; w<NW; w++){ u64 v=B[w-q]<<r; if(r && w>q) v|=B[w-q-1]>>(64-r); R[w]|=v; }
    if(any_prime && sft+2<=N) setb(R,sft+2);
  }
  u64 nz=0;
  for(u64 n=n0;n<=N;n++){ if(parity==1 && !(n&1)) continue; if(parity==2 && (n&1)) continue;
    if(!getb(R,n)){ if(nz<30) printf("%s: FAIL n=%llu\n",name,(unsigned long long)n); nz++; } }
  printf("%s: N=%llu shifts=%d failures=%llu\n",name,(unsigned long long)N,nsh,(unsigned long long)nz);
  return 0;
}
