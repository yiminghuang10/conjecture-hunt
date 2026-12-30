#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
int main(int c,char**v){ int M=atoi(v[1]); uint64_t L=12ULL<<M; uint64_t B=2*L+64; uint8_t*f=calloc(B/8+1,1);
 uint64_t a0=1,a1=2,t; uint64_t cnt=2; int m=0; uint64_t F[80]; F[0]=0;F[1]=1; for(int i=2;i<80;i++)F[i]=F[i-1]+F[i-2];
 uint64_t next=a1+1;
 // thresholds
 int mm=0; while(12ULL<<mm <= 2) mm++;
 while(1){ t=next; while(t<B && (f[t>>3]>>(t&7)&1)) t++; 
   while(mm<=M && t > (12ULL<<mm)-1){ uint64_t pred=9ULL*(1ULL<<mm)-F[mm]; printf("m=%d count=%llu pred=%llu %s\n",mm,(unsigned long long)cnt,(unsigned long long)pred,cnt==pred?"":"MISMATCH"); fflush(stdout); mm++; }
   if(mm>M) break;
   cnt++; int64_t fv=-2*(int64_t)a0+2*(int64_t)a1+2*(int64_t)t; if(fv>0 && (uint64_t)fv<B) f[fv>>3]|=1<<(fv&7);
   a0=a1; a1=t; next=t+1; }
}
