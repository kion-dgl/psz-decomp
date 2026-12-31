// FUN_overlay_20__0219e440 - readable. matched: src/ov020/FUN_overlay_20__0219e440.c
/* Start turn-walk animation and load angular speed and tolerance from command payload. */
#define OV_SELF_0219E440
#include "psz_ov020.h"

void BossReyburn_TurnToTargetEnter(unsigned char *self){unsigned char *params=*OV_PTR(unsigned char **, (self+8))+48;int value;float rounded;StageEvent_StartTrack(*OV_PTR(void **, (self+4)),0,5,4096,10);*OV_PTR(unsigned short *, (self+12))=*OV_PTR(unsigned short *, (params+34));value=*OV_PTR(signed short *, (params+32));if(value>0)rounded=0.5f+(float)(value<<12);else rounded=(float)(value<<12)-0.5f;*OV_PTR(int *, (self+16))=(int)rounded;*OV_PTR(int *, (self+20))=g_BossReyburn_ZeroFx;*OV_PTR(int *, (self+24))=*OV_PTR(int *, (params+4));}
