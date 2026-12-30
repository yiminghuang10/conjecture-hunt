#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef unsigned int U;
int n; U adj[32]; int *I;
long count(){ // I[T] = I(G[T],-1); I[0]=1; I[T]=I[T\v]-I[T\N[v]]
  long c=0; I[0]=1; U F=1u<<n;
  for(U T=1;T<F;T++){ int v=__builtin_ctz(T); U a=T&~(1u<<v); U b=a&~adj[v]; I[T]=I[a]-I[b]; if(I[T]) c++; }
  return c; }
long formula(int N){ long best=1L<<62;
  for(int k=1;k<=N;k++){ int r=N-k; // spread evenly
     int q=r/k, s=r%k; long val=(1L<<k)-k-1 + (1L<<(k-1))*( (long)s*((1L<<(q+1))-1) + (long)(k-s)*((1L<<q)-1) );
     if(val<best)best=val; }
  return best;}
int connected(){ U seen=1,fr=1; while(fr){ U nf=0; for(int v=0;v<n;v++) if(fr>>v&1) nf|=adj[v]; nf&=~seen; seen|=nf; fr=nf;} return seen==((1u<<n)-1);}
unsigned long long rs=88172645463325252ULL; unsigned long long rnd(){rs^=rs<<13;rs^=rs>>7;rs^=rs<<17;return rs;}
int main(int argc,char**argv){ n=atoi(argv[1]); int iters=atoi(argv[2]); rs+=atoi(argv[3]);
  I=malloc(sizeof(int)*(1u<<n));
  // test: K3 + 2 leaves each for n=9
  long f=formula(n); printf("n=%d formula=%ld\n",n,f);
  long best=1L<<62;
  for(int run=0;run<1000000;run++){
    memset(adj,0,sizeof adj);
    // random start: random tree + extra edges
    for(int v=1;v<n;v++){int u=rnd()%v; adj[u]|=1u<<v; adj[v]|=1u<<u;}
    int extra=rnd()%(n); for(int e=0;e<extra;e++){int a=rnd()%n,b=rnd()%n; if(a!=b){adj[a]|=1u<<b;adj[b]|=1u<<a;}}
    long cur=count(); double T=cur*0.05;
    for(int it=0;it<iters;it++){
      int a=rnd()%n,b=rnd()%n; if(a==b)continue;
      adj[a]^=1u<<b; adj[b]^=1u<<a;
      if(!connected()){adj[a]^=1u<<b; adj[b]^=1u<<a; continue;}
      long c=count();
      if(c<=cur || (double)(rnd()%1000000)/1e6 < exp((cur-c)/T)) cur=c; else {adj[a]^=1u<<b; adj[b]^=1u<<a;}
      T*=0.995; if(T<0.01)T=0.01;
      if(cur<best){best=cur; printf("run %d best=%ld (formula %ld)\n",run,best,f); if(best<f){printf("BEAT! edges:"); for(int i=0;i<n;i++)for(int j=i+1;j<n;j++) if(adj[i]>>j&1) printf(" %d-%d",i,j); printf("\n");} fflush(stdout);}
    }
  }
}
