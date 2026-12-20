static const int F[5][2]={{0,0},{60,0},{115,-52},{98,-55},{122,-60}};
// Same as decode_adpcm in ps1_sounds.cpp (end flag without repeat stops; with repeat jumps to the loop start).
int dec(const unsigned char*d,int size,int n,float*out){int s1=0,s2=0,k=0,o=0,loop=0;
 while(k<n&&o+16<=size){int sh=d[o]&15;if(sh>12)sh=12;int f=d[o]>>4;if(f>4)f=4;int fl=d[o+1];if(fl&4)loop=o;
  for(int i=0;i<28&&k<n;i++){int nb=(d[o+2+i/2]>>((i&1)*4))&15;int v=((short)(nb<<12))>>sh;v+=(s1*F[f][0]+s2*F[f][1]+32)>>6;if(v>32767)v=32767;if(v<-32768)v=-32768;out[k++]=v/32768.0f;s2=s1;s1=v;}
  if(fl&1){if(!(fl&2))break;o=loop;continue;}o+=16;}
 for(int j=k;j<n;j++)out[j]=0;return k;}
