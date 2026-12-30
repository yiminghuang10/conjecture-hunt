#include <stdio.h>
#include <stdlib.h>
typedef long long ll;
static int sq(ll x,int q){int s=0;while(x){s+=x%q;x/=q;}return s;}
static ll gcdl(ll a,ll b){while(b){ll t=a%b;a=b;b=t;}return a;}
int main(int argc,char**argv){ ll A=atoll(argv[1]),N=atoll(argv[2]);
 // sieve smallest prime factor
 int *spf=calloc(N+2,sizeof(int)); for(ll i=2;i<=N+1;i++) if(!spf[i]) for(ll j=i;j<=N+1;j+=i) if(!spf[j]) spf[j]=i;
 // ispp
 char*pp=calloc(N+2,1); for(ll i=2;i<=N+1;i++){ ll x=i; int p=spf[i]; while(x%p==0)x/=p; pp[i]=(x==1);}
 ll lastpp=2; ll checked=0;
 for(ll n=2;n<=N;n++){ if(pp[n]) lastpp=n; if(n<A||!(n&1)||pp[n]||n<3) continue;
  ll P=lastpp; int p=spf[P]; ll b=n-P; checked++;
  // primes of n
  int qs[20],nq=0; ll x=n; while(x>1){int q=spf[x]; qs[nq++]=q; while(x%q==0)x/=q;}
  int pin=0; for(int i=0;i<nq;i++) if(qs[i]==p) pin=1;
  if(!pin) qs[nq++]=p;
  for(int i=0;i<nq;i++){ int q=qs[i]; int vn=0; ll y=n; while(y%q==0){vn++;y/=q;}
    int target = vn + (q==p?1:0); int lower = (q==p && !pin)?1:vn; // lower bound
    int sn=sq(n,q); int minv=1<<30;
    for(ll k=b+1;k<n-b;k++){ if(gcdl(k,n)!=1) continue; int v=(sq(k,q)+sq(n-k,q)-sn)/(q-1); if(v<minv){minv=v; if(minv<=lower) break;} }
    if(minv!=target) printf("COUNTEREX n=%lld p=%d q=%d min_v=%d conj=%d\n",n,p,q,minv,target);
  }
  // other small primes should not divide all
  for(int q=3;q<60;q+=2){ int isp=1; for(int d=3;d*d<=q;d+=2) if(q%d==0) isp=0; if(!isp||n%q==0||q==p) continue;
    int sn=sq(n,q); int found=0; for(ll k=b+1;k<n-b;k++){ if(gcdl(k,n)!=1) continue; if(sq(k,q)+sq(n-k,q)==sn){found=1;break;} }
    if(!found) printf("EXTRA prime n=%lld q=%d\n",n,q); }
 }
 fprintf(stderr,"checked %lld odd non-prime-powers in [%lld,%lld]\n",checked,A,N);
}
