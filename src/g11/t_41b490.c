#include <string.h>
#include <stdlib.h>
#pragma intrinsic(memset)

typedef struct { short a,b,c,d; } CmdBuf;
extern int g_004c64a8;
extern unsigned char g_00a5c240[];
extern int g_00a5c63c;
extern unsigned short g_00a36606;
extern unsigned short g_00a365de;
extern unsigned char g_00a5c2a0[];
extern unsigned char g_00a5c2c0[];
extern const char g_004ad0e8[];
extern unsigned char g_004b5818[];
extern unsigned char g_004b5828[];
extern char __fastcall fn_41b210(int);
extern unsigned char __fastcall fn_41b250(int,const char*);
extern unsigned char __fastcall fn_41b2a0(int,const char*,void*,int);
extern int __fastcall fn_45a0b0(void*,int);
extern unsigned short __fastcall fn_41b3c0(unsigned char);
extern unsigned char __fastcall fn_41b2c0(int);
extern void __fastcall fn_4423d0(void*,int);
extern void __fastcall fn_442330(void);
extern int __fastcall fn_458320(void*,void*);

void __fastcall t_41b490(void){
 unsigned char mode; mode=(unsigned char)fn_41b210(0);
 if(mode==0x10){g_004c64a8=0x0f;fn_4423d0(g_004b5818,8);return;}
 if(mode!=4 && mode!=1){g_004c64a8=0x0b;return;}
 memset(g_00a5c240,0,0x400);
 if(fn_41b250(0,g_004ad0e8)){
  unsigned char saved; int checksum; unsigned int i;
  saved=fn_41b2a0(0,g_004ad0e8,g_00a5c240,0x400);
  fn_45a0b0(g_00a5c240,0x400);
  if(!saved) g_004c64a8=13;
  checksum=0;
  for(i=0;i<0x3fc;i++) checksum+=g_00a5c240[i];
  if(checksum!=g_00a5c63c){g_004c64a8=13;return;}
  fn_442330();g_004c64a8=0x10;fn_4423d0(g_004b5828,8);return;
 }else{
  unsigned short v; CmdBuf cmd;
  g_00a5c240[0]=0x53;g_00a5c240[1]=0x43;g_00a5c240[2]=0x11;g_00a5c240[3]=1;
  v=fn_41b3c0(0x35); g_00a5c240[5]=(unsigned char)v; g_00a5c240[4]=(unsigned char)(v>>8);
  v=fn_41b3c0(0x74); g_00a5c240[7]=(unsigned char)v; g_00a5c240[6]=(unsigned char)(v>>8);
  v=fn_41b3c0(0x68); g_00a5c240[9]=(unsigned char)v; g_00a5c240[8]=(unsigned char)(v>>8);
  v=fn_41b3c0(0x20); g_00a5c240[11]=(unsigned char)v; g_00a5c240[10]=(unsigned char)(v>>8);
  v=fn_41b3c0(0x45); g_00a5c240[13]=(unsigned char)v; g_00a5c240[12]=(unsigned char)(v>>8);
  v=fn_41b3c0(0x6c); g_00a5c240[15]=(unsigned char)v; g_00a5c240[14]=(unsigned char)(v>>8);
  v=fn_41b3c0(0x65); g_00a5c240[17]=(unsigned char)v; g_00a5c240[16]=(unsigned char)(v>>8);
  v=fn_41b3c0(0x6d); g_00a5c240[19]=(unsigned char)v; g_00a5c240[18]=(unsigned char)(v>>8);
  v=fn_41b3c0(0x65); g_00a5c240[21]=(unsigned char)v; g_00a5c240[20]=(unsigned char)(v>>8);
  v=fn_41b3c0(0x6e); g_00a5c240[23]=(unsigned char)v; g_00a5c240[22]=(unsigned char)(v>>8);
  v=fn_41b3c0(0x74); g_00a5c240[25]=(unsigned char)v; g_00a5c240[24]=(unsigned char)(v>>8);
  cmd.a=(short)(((unsigned short)g_00a36606 & 0x3f)<<4);
  cmd.b=(short)((unsigned short)g_00a36606>>6);
  cmd.c=16; cmd.d=1;
  fn_458320(&cmd,g_00a5c2a0);
  cmd.c=4;
  cmd.d=16;
  cmd.a=(short)((((int)g_00a365de - 1) % 16) * 64 + 24);
  cmd.b=(short)((((int)g_00a365de - 1) / 16) * 256);
  fn_458320(&cmd,g_00a5c2c0);
  if(!fn_41b2c0(0)){g_004c64a8=12;return;}
  fn_442330();g_004c64a8=16;
 }
}