// BFS level by level; children m=a*s with digsum_b(m)=s. For large d only scan window of s.
#include <gmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
int b; static unsigned char D[1<<21], A[1<<21]; char buf[1<<22];
int todig(mpz_t x, unsigned char*Dg){ // little-endian digits, returns length
  size_t n; mpz_get_str(buf,b,x); n=strlen(buf);
  for(size_t i=0;i<n;i++){int c=buf[n-1-i]; Dg[i]=(c>='0'&&c<='9')?c-'0':(c>='a'&&c<='z')?c-'a'+10:c-'A'+36;}
  return (int)n;}
int ispow(long s){ if(s<b) return 0; while(s%b==0) s/=b; return s==1;}
int main(int c,char**v){
  b=atoi(v[1]); int maxlev=atoi(v[2]); double K=atof(v[3]); long cap=atol(v[4]);
  int fullbelow=atoi(v[5]);
  mpz_t *fr=malloc(sizeof(mpz_t)*cap), *nf=malloc(sizeof(mpz_t)*cap); long nfr=1,nnf=0;
  for(long i=0;i<cap;i++){mpz_init(fr[i]);mpz_init(nf[i]);}
  mpz_set_ui(fr[0],1); mpz_t m; mpz_init(m);
  double sd=sqrt((b*b-1)/12.0);
  for(int lev=0;lev<maxlev && nfr>0;lev++){
    nnf=0; int r1=0;
    for(long i=0;i<nfr;i++){
      int da=todig(fr[i],A);
      long s0,s1; long smax=(long)(b-1)*(da+12);
      if(da<fullbelow){s0=1;s1=smax;}
      else{ double mu=(b-1)/2.0*(da+log((b-1)/2.0*da)/log(b)); double w=K*sd*sqrt(da+5); s0=(long)(mu-w); if(s0<1)s0=1; s1=(long)(mu+w); if(s1>smax)s1=smax;}
      mpz_mul_ui(m,fr[i],s0); int dm=todig(m,D); for(int k=dm;k<da+40;k++)D[k]=0; 
      long sum=0; for(int k=0;k<dm;k++) sum+=D[k];
      int len=dm;
      for(long s=s0;s<=s1;s++){
        if(sum==s){ mpz_mul_ui(m,fr[i],s); if(mpz_cmp(m,fr[i])!=0){
            if(ispow(s)){printf("POWHIT base %d level %d s=%ld digits %d\n",b,lev+1,s,len);
              FILE*f=fopen(v[6],"w"); mpz_out_str(f,10,fr[i]); fprintf(f,"\n"); mpz_out_str(f,10,m); fprintf(f,"\n"); fclose(f); fflush(stdout); return 0;}
            if(nnf<cap){mpz_set(nf[nnf++],m);} } }
        // D += A
        int carry=0; int k;
        for(k=0;k<da||carry;k++){ int t=D[k]+(k<da?A[k]:0)+carry; sum-=D[k]; if(t>=b){t-=b;carry=1;}else carry=0; D[k]=t; sum+=t; }
        if(k>len)len=k;
      }
      if(mpz_fdiv_ui(fr[i],b-1)==1%(b-1)) r1++;
    }
    int dd = nfr? (int)mpz_sizeinbase(fr[0],b):0;
    fprintf(stderr,"base %d lev %d nodes %ld (≡1:%d) digits~%d -> children %ld\n",b,lev,nfr,r1,dd,nnf); fflush(stderr);
    mpz_t*t=fr;fr=nf;nf=t;nfr=nnf;
  }
  printf("base %d DONE frontier %ld\n",b,nfr); return 0;}
