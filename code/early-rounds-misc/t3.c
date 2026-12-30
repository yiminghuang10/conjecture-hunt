#include <stdio.h>
#include <stdlib.h>
#include <math.h>
// A401850
int V[200000][3];
int main(int c,char**v){int A=atoi(v[1]),B=atoi(v[2]);
for(int n=A;n<=B;n++){int N=2*n,r=(int)sqrt(N)+1,k=0;
 for(int x=-r;x<=r;x++)for(int y=-r;y<=r;y++){int t=N-x*x-y*y;if(t<0)continue;int z=(int)llround(sqrt(t));if(z*z!=t)continue;V[k][0]=x;V[k][1]=y;V[k][2]=z;k++;if(z){V[k][0]=x;V[k][1]=y;V[k][2]=-z;k++;}}
 long cnt=0;for(int i=0;i<k;i++)for(int j=0;j<k;j++)if(V[i][0]*V[j][0]+V[i][1]*V[j][1]+V[i][2]*V[j][2]==-n)cnt++;
 cnt/=6;
 // A004016: #(x,y) x^2+xy+y^2=n
 long h=0;int R=(int)(2*sqrt(n))+2;for(int x=-R;x<=R;x++)for(int y=-R;y<=R;y++)if(x*x+x*y+y*y==n)h++;
 int sf=1;for(int p=2;p*p<=n;p++)if(n%(p*p)==0)sf=0;
 int bad=0; if((cnt>0)!=(h>0))bad|=1; if(cnt%8)bad|=2; if(sf && 3*cnt!=4*h)bad|=4;
 if(bad)printf("n=%d a=%ld hex=%ld sf=%d flags=%d\n",n,cnt,h,sf,bad);}
}
