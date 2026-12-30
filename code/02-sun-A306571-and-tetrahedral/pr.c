// A306571: n = w(w+1) + C(x+3,4) + C(y+5,6) + C(z+7,8). mode 0 pronic, mode 1 square w^2, mode 2 triangular w(w+1)/2 (2-4-6-8).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <omp.h>
typedef unsigned long long u64; typedef unsigned __int128 u128;
static int cmp(const void*a,const void*b){u64 x=*(u64*)a,y=*(u64*)b;return x<y?-1:x>y;}
int mode;
static inline u64 F(u64 w){ return mode==0? w*(w+1) : mode==1? w*w : w*(w+1)/2; }
static inline u64 winv(u64 t){ // smallest w with F(w) >= t
  if(t==0) return 0; long double s; u64 w;
  if(mode==0) s=(sqrtl(4.0L*t+1)-1)/2; else if(mode==1) s=sqrtl((long double)t); else s=(sqrtl(8.0L*t+1)-1)/2;
  w=(u64)s; if(w>2) w-=2; else w=0; while(F(w)<t) w++; return w; }
int main(int argc,char**argv){ u64 N0=atoll(argv[1]), N=atoll(argv[2]); mode=atoi(argv[3]); u64 L=1ULL<<24;
  u64 *Q=malloc(sizeof(u64)*60000000ULL); long nq=0;
  for(u64 z=0;;z++){ u128 c8=(u128)z*(z+1)*(z+2)*(z+3)*(z+4)*(z+5)*(z+6)*(z+7)/40320; if(c8>N) break;
    for(u64 y=0;;y++){ u128 c6=(u128)y*(y+1)*(y+2)*(y+3)*(y+4)*(y+5)/720; if(c8+c6>N) break;
      for(u64 x=0;;x++){ u128 c4=(u128)x*(x+1)*(x+2)*(x+3)/24; if(c8+c6+c4>N) break; Q[nq++]=(u64)(c8+c6+c4);} } }
  qsort(Q,nq,8,cmp); long u=0; for(long i=0;i<nq;i++) if(i==0||Q[i]!=Q[i-1]) Q[u++]=Q[i]; nq=u;
  fprintf(stderr,"|Q|=%ld\n",nq);
  u64 nseg=(N-N0)/L+1; long found=0; double t0=omp_get_wtime(); long done=0;
  #pragma omp parallel
  { unsigned char *B=malloc(L/8);
    #pragma omp for schedule(dynamic,1)
    for(u64 s=0;s<nseg;s++){ u64 lo=N0+s*L, hi=lo+L; if(hi>N+1) hi=N+1; memset(B,0,L/8);
      for(long i=0;i<nq && Q[i]<hi;i++){ u64 q=Q[i]; u64 w = (lo>q)? winv(lo-q):0; u64 v;
        while((v=F(w)+q)<hi){ u64 o=v-lo; B[o>>3]|=1<<(o&7); w++; } }
      for(u64 o=0;o<hi-lo;o++) if(!(B[o>>3]>>(o&7)&1)){
        #pragma omp critical
        { found++; if(found<=50) {printf("ZERO n=%llu\n",lo+o); fflush(stdout);} } }
      #pragma omp atomic
      done++;
      if(omp_get_thread_num()==0 && done%64==0) {fprintf(stderr,"done %ld/%llu segs t=%.0f\n",done,nseg,omp_get_wtime()-t0);}
    }
    free(B); }
  printf("mode %d range [%llu,%llu] zeros=%ld time=%.0fs\n",mode,N0,N,found,omp_get_wtime()-t0); }
