#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef unsigned int U;
int n; U adj[32];
#define PC __builtin_popcount
static int alphaS(U X){ if(!X) return 0; int v=__builtin_ctz(X); U r=X&~(1u<<v);
  // max: exclude v, or include v
  int a=alphaS(r); int b=1+alphaS(r&~adj[v]); return a>b?a:b; }
static int matchS(U X){ // max matching in G[X]
  if(!X) return 0; int v=__builtin_ctz(X); U r=X&~(1u<<v); int best=matchS(r);
  U nb=adj[v]&r; while(nb){int u=__builtin_ctz(nb); nb&=nb-1; int t=1+matchS(r&~(1u<<u)); if(t>best)best=t;} return best;}
static int gamma2(){ U all=(1u<<n)-1; int best=n;
  for(U D=0;D<=all;D++){ int c=PC(D); if(c>=best) continue; int ok=1; for(int v=0;v<n&&ok;v++) if(!(D>>v&1) && PC(adj[v]&D)<2) ok=0; if(ok) best=c;} return best;}
static int gammat(){ U all=(1u<<n)-1; int best=n+1;
  for(U D=1;D<=all;D++){ int c=PC(D); if(c>=best) continue; int ok=1; for(int v=0;v<n&&ok;v++) if(!(adj[v]&D)) ok=0; if(ok) best=c;} return best;}
static int idom(){ U all=(1u<<n)-1; int best=n;
  for(U D=1;D<=all;D++){ int c=PC(D); if(c>=best) continue; int ok=1; for(int v=0;v<n&&ok;v++){ if(D>>v&1){ if(adj[v]&D) ok=0;} else if(!(adj[v]&D)) ok=0;} if(ok) best=c;} return best;}
static int pathcover(){ // min number of vertex-disjoint paths covering V
  static unsigned char hp[1<<12][12]; U all=(1u<<n)-1; static unsigned char ok[1<<12];
  memset(hp,0,sizeof(hp)); for(U m=1;m<=all;m++){ ok[m]=0; if(PC(m)==1){ int v=__builtin_ctz(m); hp[m][v]=1; ok[m]=1; continue;} for(int v=0;v<n;v++) if(m>>v&1){ U pm=m&~(1u<<v); U nb=adj[v]&pm; while(nb){int u=__builtin_ctz(nb); nb&=nb-1; if(hp[pm][u]){hp[m][v]=1;break;}} if(hp[m][v]) ok[m]=1;} }
  static unsigned char pc[1<<12]; pc[0]=0; for(U m=1;m<=all;m++){ int low=__builtin_ctz(m); int b=99; for(U s=m; s; s=(s-1)&m) if((s>>low&1) && ok[s]){ int t=1+pc[m&~s]; if(t<b)b=t;} pc[m]=b;} return pc[all]; }
static int sw(U*a){ // max over subsets of min degree in subgraph: degeneracy via peeling
  U S=(1u<<n)-1; int best=0; while(S){ int md=99,mv=-1; for(int v=0;v<n;v++) if(S>>v&1){int d=PC(a[v]&S); if(d<md){md=d;mv=v;}} if(md>best)best=md; S&=~(1u<<mv);} return best;}
static void dist(int s,int*d){ for(int i=0;i<n;i++)d[i]=-1; d[s]=0; U fr=1u<<s, seen=fr; int k=0; while(fr){ k++; U nx=0; for(int v=0;v<n;v++) if(fr>>v&1) nx|=adj[v]; nx&=~seen; for(int v=0;v<n;v++) if(nx>>v&1) d[v]=k; seen|=nx; fr=nx;} }
int cmp(const void*a,const void*b){return *(int*)a-*(int*)b;}
long cnt=0; long viol[20];
const char* names[]={"384b","389a","389a_fl","389a_ce","392e","392f","395a","399c","402","418b","434d","434e","111"};
void report(int k,const char*g6,const char*info){ if(viol[k]<3) printf("VIOL %s %s %s\n",names[k],g6,info); viol[k]++; fflush(stdout);}
int main(){ char line[256];
 while(fgets(line,256,stdin)){ line[strcspn(line,"\n")]=0; char*s=line; n=s[0]-63; memset(adj,0,sizeof adj);
  int bit=0,k=1; for(int j=1;j<n;j++)for(int i=0;i<j;i++){ int byte=s[k+bit/6]-63; int b=(byte>>(5-bit%6))&1; bit++; if(b){adj[i]|=1u<<j; adj[j]|=1u<<i;} }
  if(n<3) continue; cnt++; U all=(1u<<n)-1;
  int deg[32],sd[32],mind=99,maxd=0; for(int v=0;v<n;v++){deg[v]=PC(adj[v]); sd[v]=deg[v]; if(deg[v]<mind)mind=deg[v]; if(deg[v]>maxd)maxd=deg[v];}
  qsort(sd,n,sizeof(int),cmp);
  int mult=0; for(int v=0;v<n;v++){int c=0; for(int u=0;u<n;u++) if(sd[u]==sd[v]) c++; if(c>mult)mult=c;}
  U A=0,A2=0,Ale2=0,AD=0; for(int v=0;v<n;v++){ if(deg[v]==mind)A|=1u<<v; if(deg[v]==2)A2|=1u<<v; if(deg[v]<=2)Ale2|=1u<<v; if(deg[v]==maxd)AD|=1u<<v;}
  U NA=0,NA2=0; for(int v=0;v<n;v++){ if(adj[v]&A) NA|=1u<<v; if(adj[v]&A2) NA2|=1u<<v; }
  int g2=gamma2(); int mu=matchS(all); if(getenv("DBG")){printf("%s %d %d %d\n",line,g2,idom(),mu); continue;} int muNA2=matchS(NA2);
  char info[200];
  // 384b triangles
  { int tri[32]; U T[2]={0,0}; int Tc=0; unsigned long long Ts=0; for(int v=0;v<n;v++){ int t=0; U nb=adj[v]; for(int u=0;u<n;u++) if(nb>>u&1) t+=PC(adj[u]&nb); t/=2; tri[v]=t; if(!(Ts>>t&1ULL)){Ts|=1ULL<<(t<64?t:63);} }
    Tc=__builtin_popcountll(Ts); int rhs=(int)floor(n - Tc/2.0); if(g2>rhs){sprintf(info,"g2=%d n=%d |T|=%d",g2,n,Tc); report(0,line,info);} }
  // 389a
  { int a2=PC(Ale2); int qs[3]; qs[0]= (n%4==0)? sd[n/4-1] : -1; int kf=n/4; if(kf<1)kf=1; qs[1]=sd[kf-1]; int kc=(n+3)/4; qs[2]=sd[kc-1];
    for(int t=0;t<3;t++){ if(qs[t]<0) continue; int rhs=mult*(qs[t]+a2)-1; if(g2>rhs){sprintf(info,"g2=%d mult=%d q=%d A2=%d",g2,mult,qs[t],a2); report(1+t,line,info);} } }
  // 392e,392f
  { int rhs=mu+muNA2+PC(A); if(g2>rhs){sprintf(info,"g2=%d mu=%d muNA2=%d Ad=%d",g2,mu,muNA2,PC(A)); report(4,line,info);}
    int X=0; for(int v=0;v<n;v++) if(PC(adj[v]&NA)==1) X++; rhs=mu+muNA2+X; if(g2>rhs){sprintf(info,"g2=%d mu=%d muNA2=%d X=%d",g2,mu,muNA2,X); report(5,line,info);} }
  // 395a: M = vertices whose degree has max frequency, ties -> smaller degree
  { int f[32]={0}; for(int v=0;v<n;v++) f[deg[v]]++; int bd=-1; for(int d=0;d<n;d++) if(f[d]>0 && (bd<0 || f[d]>f[bd])) bd=d; int Mc=f[bd];
    int rhs=Mc+matchS(all&~A)+muNA2; if(g2>rhs){sprintf(info,"g2=%d M=%d muVA=%d muNA2=%d",g2,Mc,matchS(all&~A),muNA2); report(6,line,info);} }
  // 399c
  { int WP=0; for(int k2=1;k2<=n;k2++) if(k2+sd[k2-1]<=n) WP=k2; int li[32],ml=99; for(int v=0;v<n;v++){li[v]=alphaS(adj[v]); if(li[v]<ml)ml=li[v];} int Mc=0; for(int v=0;v<n;v++) if(li[v]==ml)Mc++;
    if(3*g2 > 2*WP+6*Mc){sprintf(info,"g2=%d WP=%d M=%d",g2,WP,Mc); report(7,line,info);} }
  // 402
  { int iso=0; for(int v=0;v<n;v++) if((A>>v&1) && !(adj[v]&A)) iso++; int Y=0; for(int v=0;v<n;v++) if(PC(adj[v]&AD)==1) Y++;
    if(2*(iso+Y) < g2){ int gt=gammat(); if(g2>2*(iso+Y+gt)){sprintf(info,"g2=%d iso=%d Y=%d gt=%d",g2,iso,Y,gt); report(8,line,info);} } }
  if(n>3){ int iG=idom();
   // 418b
   { int aVA=alphaS(all&~A); int eNA=0; for(int v=0;v<n;v++) if(NA>>v&1) eNA+=PC(adj[v]&NA); eNA/=2;
     if(iG > aVA+eNA){ int p=pathcover(); if(iG>aVA+eNA*p){sprintf(info,"i=%d aVA=%d eNA=%d p=%d",iG,aVA,eNA,p); report(9,line,info);} } }
   // 434d/e
   { U cmp_[32]; for(int v=0;v<n;v++) cmp_[v]=all&~adj[v]&~(1u<<v); int SW=sw(cmp_);
     int D[32][32], ecc[32], rad=99, dia=0; for(int v=0;v<n;v++){ dist(v,D[v]); ecc[v]=0; for(int u=0;u<n;u++) if(D[v][u]>ecc[v]) ecc[v]=D[v][u]; if(ecc[v]<rad)rad=ecc[v]; if(ecc[v]>dia)dia=ecc[v];}
     U C=0,B=0; for(int v=0;v<n;v++){ if(ecc[v]==rad)C|=1u<<v; if(ecc[v]==dia)B|=1u<<v;}
     int eC=0; for(int v=0;v<n;v++) if(!(C>>v&1)){ int m=99; for(int u=0;u<n;u++) if(C>>u&1 && D[v][u]<m) m=D[v][u]; if(m>eC)eC=m;}
     if(iG > SW-eC+2){sprintf(info,"i=%d SW=%d eccC=%d",iG,SW,eC); report(11,line,info);}
     U NB=B; for(int v=0;v<n;v++) if(B>>v&1) NB|=adj[v];
     int comp=0; U rem=NB; while(rem){ U fr=rem&-rem, seen=fr; while(fr){ U nx=0; for(int v=0;v<n;v++) if(fr>>v&1) nx|=adj[v]; nx&=NB&~seen; seen|=nx; fr=nx;} rem&=~seen; comp++; }
     if(iG > SW-comp+2){sprintf(info,"i=%d SW=%d comp=%d",iG,SW,comp); report(10,line,info);} }
  }
  // 111
  { int alpha=alphaS(all); int cd[32],mx=-1; for(int v=0;v<n;v++){cd[v]=n-1-deg[v]; if(cd[v]>mx)mx=cd[v];} U S=0; for(int v=0;v<n;v++) if(cd[v]==mx) S|=1u<<v; U NS=0; for(int v=0;v<n;v++) if(S>>v&1) NS|= all&~adj[v]&~(1u<<v);
    double lsum=0; for(int v=0;v<n;v++) lsum+=alphaS(adj[v]); double lav=lsum/n; double rhs=ceil(1+PC(NS)*(lav-1)-1e-9);
    if(alpha>rhs+1e-9){sprintf(info,"alpha=%d NS=%d lavg=%.4f",alpha,PC(NS),lav); report(12,line,info);} }
 }
 fprintf(stderr,"graphs=%ld\n",cnt); for(int k=0;k<13;k++) if(viol[k]) printf("TOTAL %s %ld\n",names[k],viol[k]);
}
