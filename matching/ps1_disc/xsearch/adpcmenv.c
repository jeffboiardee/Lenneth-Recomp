// Decodes a flat file as PS1 SPU ADPCM (16-byte blocks, state carried through) and writes each block's RMS (float32).
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
static const int F[5][2]={{0,0},{60,0},{115,-52},{98,-55},{122,-60}};
int main(int c,char**v){FILE*in=fopen(v[1],"rb"),*out=fopen(v[2],"wb");fseek(in,atoi(v[3]),SEEK_SET);unsigned char b[16];int s1=0,s2=0;
 while(fread(b,1,16,in)==16){int sh=b[0]&15,fl=b[0]>>4;if(fl>4)fl=0;if(sh>12)sh=9;double acc=0;
  for(int i=0;i<28;i++){int n=(b[2+i/2]>>((i&1)*4))&15;int x=(short)(n<<12);x>>=sh;x+=(s1*F[fl][0]+s2*F[fl][1]+32)>>6;if(x>32767)x=32767;if(x<-32768)x=-32768;s2=s1;s1=x;acc+=(double)x*x;}
  float r=(float)sqrt(acc/28);fwrite(&r,4,1,out);}
 return 0;}
