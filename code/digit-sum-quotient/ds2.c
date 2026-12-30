#include <gmp.h>
#include <stdio.h>
#include <stdlib.h>
int b; long long nodes=0, LIM; int maxd=0; char buf[1<<22];
int ispow(long s){ if(s<b) return 0; while(s%b==0) s/=b; return s==1;}
size_t ndigits(mpz_t m){ return mpz_sizeinbase(m,b);} // exact or +1
int dsum(mpz_t m){ mpz_get_str(buf,b,m); int s=0; for(char*p=buf;*p;p++){int c=*p; s+= (c>='0'&&c<='9')?c-'0':(c>='a'&&c<='z')?c-'a'+10:c-'A'+36;} return s;}
void dfs(mpz_t a,int depth){
  if(depth>maxd){ maxd=depth; if(maxd%100==0){fprintf(stderr,"base %d maxd %d nodes %lld digits %zu\n",b,maxd,nodes,mpz_sizeinbase(a,b));fflush(stderr);} }
  if(++nodes>LIM){printf("base %d LIMIT nodes %lld maxdepth %d\n",b,nodes,maxd);exit(0);}
  if((nodes & ((1<<20)-1))==0){fprintf(stderr,"base %d nodes %lld depth %d maxd %d\n",b,nodes,depth,maxd);}
  long am = mpz_fdiv_ui(a,b-1); long g=b-1;
  mpz_t m; mpz_init(m);
  for(long s=1;;s++){
    mpz_mul_ui(m,a,s);
    if(s>(long)(b-1)*(long)ndigits(m)) break;
    if(b>2 && ((am-1+g)%g)*(s%g)%g!=0) continue; // need a*s ≡ s mod b-1
    int d=dsum(m);
    if(d==s && mpz_cmp(m,a)!=0){
      if(ispow(s)){printf("POWHIT base %d depth %d s=%ld m=",b,depth+1,s); mpz_out_str(stdout,10,m); printf("\nparent=");mpz_out_str(stdout,10,a);printf("\n"); fflush(stdout); exit(0);}
      dfs(m,depth+1);
    }
  }
  mpz_clear(m);
}
int main(int c,char**v){b=atoi(v[1]);LIM=atoll(v[2]);mpz_t one;mpz_init_set_ui(one,1);dfs(one,0);printf("base %d FINITE nodes %lld maxdepth %d\n",b,nodes,maxd);}
