// For consecutive primes p<q, A = (p,q) integers; T(A) = {a in A: a | lcm(A\{a})}; check T(T(A)) empty.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef unsigned long long u64;
uint32_t *spf;
int nf[4096]; u64 fp[4096][20]; u64 fpe[4096][20]; // prime powers per element
int main(int argc,char**argv){ u64 N=atoll(argv[1]);
 spf=calloc(N+1,4); for(u64 i=2;i<=N;i++) if(!spf[i]){ spf[i]=i; if(i*i<=N) for(u64 j=i*i;j<=N;j+=i) if(!spf[j]) spf[j]=i; }
 u64 p=2; long cnt=0, maxT=0;
 u64 A[4096]; int inT[4096];
 for(u64 q=3;q<=N;q++){ if(spf[q]!=q) continue;
   int g=q-p-1; if(g>=2){ // elements p+1..q-1
     for(int t=0;t<g;t++){ u64 x=p+1+t; A[t]=x; nf[t]=0; while(x>1){ u64 r=spf[x], pe=1; while(x%r==0){x/=r; pe*=r;} fp[t][nf[t]]=r; fpe[t][nf[t]]=pe; nf[t]++; } }
     // T1: a in T iff for each prime power r^e || a, some other element b in A has r^e | b
     int idx[4096]; int k=0;
     for(int t=0;t<g;t++){ int ok=1; for(int s=0;s<nf[t]&&ok;s++){ u64 pe=fpe[t][s]; // multiples of pe in (p,q) other than A[t]
          u64 first=((p+1+pe-1)/pe)*pe; int c=0; for(u64 v=first; v<q; v+=pe){ if(v!=A[t]){c=1;break;} } if(!c) ok=0; }
       if(ok) idx[k++]=t; }
     if(k>maxT) maxT=k;
     // T2 on set S = idx
     int bad=0;
     for(int a=0;a<k;a++){ int t=idx[a]; int ok=1; for(int s=0;s<nf[t]&&ok;s++){ u64 pe=fpe[t][s]; int c=0; for(int b=0;b<k;b++){ if(b==a) continue; if(A[idx[b]]%pe==0){c=1;break;} } if(!c) ok=0; } if(ok){bad=1; printf("FAIL p=%llu q=%llu element %llu |T1|=%d\n",p,q,A[t],k);} }
     if(bad){ printf(" T1 = "); for(int a=0;a<k;a++) printf("%llu ",A[idx[a]]); printf("\n"); fflush(stdout); cnt++; }
   }
   p=q; }
 fprintf(stderr,"done N=%llu fails=%ld maxT1=%ld\n",N,cnt,maxT);
}
