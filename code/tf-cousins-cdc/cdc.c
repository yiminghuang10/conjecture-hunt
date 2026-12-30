#include <stdio.h>
#include <string.h>
// read graph6 lines, output graph6 of canonical double cover (2n vertices)
int main(){ char line[512]; static int A[64][64];
  while(fgets(line,sizeof line,stdin)){ if(line[0]=='>') continue; int n=line[0]-63; char*p=line+1; memset(A,0,sizeof A); int bit=0;
    for(int j=1;j<n;j++) for(int i=0;i<j;i++){ int byte=bit/6,off=5-bit%6; if(((p[byte]-63)>>off)&1){A[i][j]=A[j][i]=1;} bit++; }
    int N=2*n; char out[1024]; int o=0; out[o++]=N+63; int acc=0,cnt=0;
    for(int j=1;j<N;j++) for(int i=0;i<j;i++){ int e=0; if(i<n && j>=n) e=A[i][j-n]; acc=(acc<<1)|e; cnt++; if(cnt==6){out[o++]=acc+63; acc=0;cnt=0;} }
    if(cnt){ acc<<=(6-cnt); out[o++]=acc+63; } out[o]=0; puts(out); }
}
