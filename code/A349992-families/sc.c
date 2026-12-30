#include <stdio.h>
#include <stdlib.h>
#include <math.h>
typedef long long ll; typedef unsigned long long ull;
static int issq(ll v){ if(v<0) return 0; ll r=(ll)sqrtl((long double)v); while(r*r>v) r--; while((r+1)*(r+1)<=v) r++; return r*r==v;}
static ll isqrt(ll v){ ll r=(ll)sqrtl((long double)v); while(r*r>v) r--; while((r+1)*(r+1)<=v) r++; return r;}
// A349661: x^4 + y^2 + (z^2+4^w)/2 ; count (x,y,z,w) nonneg
ll f661(ll n,int lim){ ll c=0; for(ll x=0;x*x*x*x<=n;x++){ ll r=n-x*x*x*x; for(ll p=1,w=0;p<=2*r;p*=4,w++){ // z^2 = 2(r - y^2) - p
   for(ll y=0;y*y<=r;y++){ ll t=2*(r-y*y)-p; if(t<0) break; if(issq(t)){c++; if(lim&&c>=lim) return c;} } } } return c;}
ll f012(ll n,int lim){ ll c=0; for(ll x=0;4*x*x*x*x<=n;x++){ ll r=n-4*x*x*x*x; for(ll p=1;p<=2*r;p*=4){ for(ll y=0;y*y<=r;y++){ ll t=2*(r-y*y)-p; if(t<0) break; if(issq(t)){c++; if(lim&&c>=lim) return c;}}}} return c;}
ll f992(ll n,int lim){ ll c=0; for(ll x=0;x*x*x*x<=n;x++){ ll r=n-x*x*x*x; for(ll p=2;p<=8;p*=4){ for(ll y=0;y*y<=r;y++){ ll t=3*(r-y*y)-p; if(t<0) break; if(issq(t)){c++; if(lim&&c>=lim) return c;}}}} return c;}
ll f942(ll n,int lim){ ll c=0; for(ll a=0;a*a*a*a<=n;a++){ ll r=n-a*a*a*a; for(ll cc=0;cc*cc*cc*cc<=25*r;cc++){ ll M=25*r-cc*cc*cc*cc; for(ll b=0;25*b*b<=M;b++){ if(issq(M-25*b*b)){c++; if(lim&&c>=lim) return c;}}}} return c;}
int main(int argc,char**argv){ int which=atoi(argv[1]); ll m=atoll(argv[2]); ll base=atoll(argv[3]); int K=atoi(argv[4]);
  ll n=m; for(int k=0;k<=K;k++){ ll v= which==1?f661(n,0):which==2?f012(n,0):which==3?f992(n,0):f942(n,0); printf("%lld*%lld^%d = %lld : a=%lld\n",m,base,k,n,v); fflush(stdout); n*=base; } }
