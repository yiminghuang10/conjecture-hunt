#include <stdio.h>
#include <math.h>
#include <stdlib.h>
typedef unsigned __int128 u128;
int main(int c,char**v){ unsigned long long X=strtoull(v[1],0,10);
 for(unsigned long long x=2;x<=X;x++){ u128 t=(u128)x*x*x-2*(u128)x+1;
   long double r=sqrtl((long double)t); u128 s=(u128)r;
   for(int d=-2;d<=2;d++){ u128 q=s+d; if(q*q==t) printf("x=%llu\n",x);} }
 printf("done %llu\n",X); }
