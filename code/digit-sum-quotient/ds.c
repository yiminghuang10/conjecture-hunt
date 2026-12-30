#include <gmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// DFS over tree from 1 in base b; children of a: m=a*s with digitsum_b(m)=s, m!=a.
int b; long long nodes=0, LIM; int maxd=0; char buf[1<<20];
int dsum(mpz_t m, int *nd){ mpz_get_str(buf,b,m); int s=0,n=0; for(char*p=buf;*p;p++){int c=*p; int v = (c>='0'&&c<='9')?c-'0':(c>='a'&&c<='z')?c-'a'+10:c-'A'+36; s+=v;n++;} *nd=n; return s;}
int ispow(long s){ if(s<b) return 0; while(s%b==0) s/=b; return s==1;}
void dfs(mpz_t a,int depth){
  if(depth>maxd) maxd=depth;
  if(++nodes>LIM){printf("LIMIT nodes %lld maxdepth %d\n",nodes,maxd);exit(0);}
  mpz_t m; mpz_init(m);
  for(long s=1;;s++){
    mpz_mul_ui(m,a,s); int nd; int d=dsum(m,&nd);
    if(s>(long)(b-1)*nd) break;
    if(d==s && mpz_cmp(m,a)!=0){
      if(ispow(s)){printf("POWHIT base %d depth %d s=%ld m=",b,depth+1,s); mpz_out_str(stdout,10,m); printf("\nparent=");mpz_out_str(stdout,10,a);printf("\n"); exit(0);}
      dfs(m,depth+1);
    }
  }
  mpz_clear(m);
}
int main(int c,char**v){b=atoi(v[1]);LIM=atoll(v[2]);mpz_t one;mpz_init_set_ui(one,1);dfs(one,0);printf("base %d FINITE nodes %lld maxdepth %d\n",b,nodes,maxd);}
