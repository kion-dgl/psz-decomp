// FUN_overlay_20__0219d68c - readable. matched: src/ov020/FUN_overlay_20__0219d68c.c
/* Face the target player, start walk/charge animation, and reset charge timer. */
#define OV_SELF_0219D68C
#include "psz_ov020.h"

void BossReyburn_RushChargeEnter(unsigned char *self){unsigned char *owner=*OV_PTR(unsigned char **, (self+4)),*params=*OV_PTR(unsigned char **, (self+8))+48;BossReyburnVec3 target,delta;unsigned short angle;*OV_PTR(int *, (self+20))=g_BossReyburn_ZeroFx;*OV_PTR(int *, (self+24))=*OV_PTR(signed short *, (params+24))<<12;StageEvent_StartTrack(owner,0,5,4096,10);if(G10_ActorGetWorldPos(*OV_PTR(int *, (params+4)),&target)){G10_Vec3Sub(&delta,&target,(BossReyburnVec3 *)(owner+56));delta.y=0;G8Vec3_NormalizeInPlace(&delta);angle=FX_AcosIdx(delta.z);if(delta.x<0)angle=(unsigned short)(65536-angle);*OV_PTR(unsigned short *, (self+16))=angle;}else *OV_PTR(unsigned short *, (self+16))=*OV_PTR(unsigned short *, (owner+68));*OV_PTR(int *, (self+12))=0;}
