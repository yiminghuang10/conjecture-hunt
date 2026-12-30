#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int c,char**v){int A=atoi(v[1]),B=atoi(v[2]);int N=A*B+10;char*s=calloc(N,1);int*pi=calloc(N,4);memset(s,1,N);s[0]=s[1]=0;
for(long i=2;i*i<N;i++)if(s[i])for(long j=i*i;j<N;j+=i)s[j]=0;for(int i=1;i<N;i++)pi[i]=pi[i-1]+s[i];
double worst=9;for(int a=2;a<=A;a++)for(int b=a+1;b<=B;b++){int x=a,y=b;while(y){int t=x%y;x=y;y=t;}if(x>1)continue;int g=a*b-a-b;int rep=0;for(int k=0;k*b<=g;k++)for(int n=k*b;n<=g;n+=a)rep+=s[n];
int P=pi[g];if(P<1)continue;double r=(double)(P-rep)/P;if(2*(P-rep)<P)printf("CE a=%d b=%d g=%d pi=%d nonrep=%d\n",a,b,g,P,P-rep);if(r<worst){worst=r;printf("min %d %d %f\n",a,b,r);}}}
