// mode 1 (A306462): n = w(2w-1) [w>=1] + C(x+2,3)+C(y+3,4)+C(z+4,5)
// mode 2 (A306471): n = w(2w+1) [w>=0] + same
// mode 3 (A306471 conj2, r=0): n = (2w)^2 + C(x,3)+C(y,4)+C(z,5)
// mode 4 (A306471 conj2, r=1): n = (2w+1)^2 + ...
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef unsigned long long u64;
static int cmp(const void*a,const void*b){u64 x=*(u64*)a,y=*(u64*)b;return x<y?-1:x>y;}
int main(int argc,char**argv){ u64 N=atoll(argv[1]); int mode=atoi(argv[2]);
  u64 W=(N>>6)+1; uint64_t *S=calloc(W,8);
  // S = hex-like(w) + tetra(x)
  static u64 A[2000000],B[2000000]; int na=0,nb=0;
  for(u64 w=0;;w++){ u64 h; if(mode==1){ if(w==0) continue; h=w*(2*w-1);} else if(mode==2) h=w*(2*w+1); else if(mode==3) h=4*w*w; else h=(2*w+1)*(2*w+1); if(h>N) break; A[na++]=h; }
  for(u64 x=0;;x++){ u64 t=x*(x+1)*(x+2)/6; if(t>N) break; B[nb++]=t; }
  for(int i=0;i<na;i++) for(int j=0;j<nb && A[i]+B[j]<=N;j++){ u64 v=A[i]+B[j]; S[v>>6]|=1ULL<<(v&63);} 
  // Q = P4(y)+P5(z)
  static u64 P4[100000],P5[100000],Q[20000000]; int n4=0,n5=0; long nq=0;
  for(u64 y=0;;y++){ u64 t=y*(y+1)*(y+2)*(y+3)/24; if(t>N) break; P4[n4++]=t; }
  for(u64 z=0;;z++){ unsigned __int128 t=(unsigned __int128)z*(z+1)*(z+2)*(z+3)*(z+4)/120; if(t>N) break; P5[n5++]=(u64)t; }
  for(int i=0;i<n4;i++) for(int j=0;j<n5 && P4[i]+P5[j]<=N;j++) Q[nq++]=P4[i]+P5[j];
  qsort(Q,nq,8,cmp);
  u64 cnt=0,last=0; u64 start = (mode==1)?1:0; if(mode>=3) start=1;
  for(u64 n=start;n<=N;n++){ int ok=0; for(long k=0;k<nq && Q[k]<=n;k++){ u64 r=n-Q[k]; if(S[r>>6]>>(r&63)&1){ok=1;break;} }
    if(!ok){cnt++; last=n; if(cnt<=40) printf("%llu ",n);} }
  printf("\nmode %d N=%llu failures=%llu largest=%llu (|Q|=%ld)\n",mode,N,cnt,last,nq); }
