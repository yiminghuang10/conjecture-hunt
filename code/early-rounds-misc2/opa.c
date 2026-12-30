#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef unsigned long long u64;
// sigma for odd n via sieve of divisors sums (only odd indices): s[i] for n=2i+1
int cmpd(const void*a,const void*b){u64 x=*(u64*)a,y=*(u64*)b; return x<y?1:x>y?-1:0;}
u64 divs[20000]; int nd;
u64 suf[20000];
long nodes;
int dfs(int i,u64 rem){ if(rem==0) return 1; if(i>=nd) return 0; if(suf[i]<rem) return 0; if(++nodes>50000000) return -1;
  for(int k=i;k<nd;k++){ if(divs[k]<=rem){ if(suf[k]<rem) return 0; int r=dfs(k+1,rem-divs[k]); if(r) return r; } } return 0; }
int main(int argc,char**argv){ u64 N=atoll(argv[1]); u64 H=N/2+1;
 u64 *s=calloc(H,8); // s[i] = sigma(2i+1)
 for(u64 d=1; d<=N; d+=2) for(u64 m=d; m<=N; m+=2*d) s[m/2]+=d;
 fprintf(stderr,"sieve done\n");
 // abundant flag; primitive: no proper divisor abundant. Mark: for each abundant a, all odd multiples 3a,5a... are non-primitive
 uint8_t *nonprim=calloc(H,1);
 long cnt=0, bad=0;
 for(u64 n=1;n<=N;n+=2){ if(s[n/2]>2*n){ if(!nonprim[n/2]){ // primitive
       cnt++;
       // divisors of n
       nd=0; for(u64 d=1; d*d<=n; d+=2) if(n%d==0){ divs[nd++]=d; if(d*d!=n) divs[nd++]=n/d; }
       qsort(divs,nd,8,cmpd); // descending, divs[0]=n
       // exclude n itself
       memmove(divs,divs+1,(nd-1)*8); nd--;
       suf[nd]=0; for(int k=nd-1;k>=0;k--) suf[k]=suf[k+1]+divs[k];
       nodes=0; int r=dfs(0,(n+1)/2);
       if(r!=1){ bad++; printf("n=%llu result=%d sigma=%llu nd=%d\n",n,r,s[n/2],nd); fflush(stdout);} }
     for(u64 m=3*n; m<=N; m+=2*n) nonprim[m/2]=1; } }
 fprintf(stderr,"done N=%llu odd primitive abundant=%ld bad=%ld\n",N,cnt,bad);
}
