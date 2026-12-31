// FUN_overlay_21__021997a8 - readable. matched: src/ov021/FUN_overlay_21__021997a8.c
/* Construct the Octo Diablo AI host, reset embedded handles, and allocate its 20 states. */
#define OV_SELF_021997A8
#define OV_ARM_02001540
#include "psz_ov021.h"

void *BossOctoDiablo_AiCtor(void *self){void *child;int i;StageStateHost_CtorA(self);OV_VPTR_AT(self,0)=g_BossOctoDiablo_AiHostVtable;
OV_S32_AT(self,0x30)=0;OV_S32_AT(self,0x34)=0;OV_S32_AT(self,0x38)=0;OV_S32_AT(self,0x3c)=0;OV_S32_AT(self,0x40)=0;OV_S32_AT(self,0x44)=0;OV_S32_AT(self,0x48)=0;OV_S32_AT(self,0x4c)=0;OV_S32_AT(self,0x50)=0;OV_S32_AT(self,0x54)=0;OV_S32_AT(self,0x58)=0;OV_S32_AT(self,0x5c)=0;OV_S32_AT(self,0x60)=0;OV_S32_AT(self,0x64)=0;OV_S32_AT(self,0x68)=0;OV_S32_AT(self,0x6c)=0;OV_S32_AT(self,0x70)=0;OV_S32_AT(self,0x74)=0;OV_S32_AT(self,0x78)=0;OV_S32_AT(self,0x7c)=0;OV_S32_AT(self,0x80)=0;
OV_U8_AT(self, 0x84)=0;OV_S32_AT(self,0x88)=0;OV_S32_AT(self,0x8c)=-1;OV_S32_AT(self,0xa0)=0;OV_S32_AT(self,0xa4)=0;OV_S32_AT(self,0xa8)=-1;OV021_VEC_AT(self, 0xac)=g_BossOctoDiablo_ZeroVec;
OV_S32_AT(self,0xb8)=0;OV_S32_AT(self,0xbc)=0;OV_S32_AT(self,0xc0)=0;OV_S32_AT(self,0xc4)=0;OV_S32_AT(self,0xc8)=0;OV_S32_AT(self,0xcc)=0;OV_S32_AT(self,0xd0)=0;OV_S32_AT(self,0xd4)=0;OV_S32_AT(self,0xd8)=0;OV_S32_AT(self,0xdc)=0;OV_S32_AT(self,0xe0)=0;OV_S32_AT(self,0xf4)=0;OV_S32_AT(self,0xf8)=0;
Mem_FillZeroBytes(OV_OFF_PTR(self, 0xfc),0,8);OV_S32_AT(self,0x100)=-1;Mem_FillZeroBytes(OV_OFF_PTR(self, 0x104),0,8);OV_S32_AT(self,0x108)=-1;Mem_FillZeroBytes(OV_OFF_PTR(self, 0x10c),0,8);OV_S32_AT(self,0x110)=-1;
i=0;do{OV021_S32_STRIDE(self, i, 4, 0x90)=0;i++;}while(i<4);
child=psz_new(0x14);if(child)child=BossOctoDiablo_State00IntroCtor(child);OV_VPTR_AT(self,0x30)=child;
child=psz_new(0x10);if(child)child=BossOctoDiablo_State01PhaseEmergeCtor(child);OV_VPTR_AT(self,0x34)=child;
child=psz_new(0x10);if(child)child=BossOctoDiablo_State02IdleCtor(child);OV_VPTR_AT(self,0x38)=child;
child=psz_new(0x14);if(child)child=BossOctoDiablo_State03WaitCtor(child);OV_VPTR_AT(self,0x3c)=child;
child=psz_new(0xc);if(child)child=BossOctoDiablo_State04TurnCtor(child);OV_VPTR_AT(self,0x40)=child;
child=psz_new(0x1c);if(child)child=BossOctoDiablo_State05SlamCtor(child);OV_VPTR_AT(self,0x44)=child;
child=psz_new(0x28);if(child)child=BossOctoDiablo_State06InkBarrageCtor(child);OV_VPTR_AT(self,0x48)=child;
child=psz_new(0x20);if(child)child=BossOctoDiablo_State07DiveGrabCtor(child);OV_VPTR_AT(self,0x4c)=child;
child=psz_new(0x14);if(child)child=BossOctoDiablo_State08GrabRecoverCtor(child);OV_VPTR_AT(self,0x50)=child;
child=psz_new(0x24);if(child)child=BossOctoDiablo_State09GrabHoldCtor(child);OV_VPTR_AT(self,0x54)=child;
child=psz_new(0x24);if(child)child=BossOctoDiablo_State10GrabThrowACtor(child);OV_VPTR_AT(self,0x58)=child;
child=psz_new(0x28);if(child)child=BossOctoDiablo_State11GrabThrowBCtor(child);OV_VPTR_AT(self,0x5c)=child;
child=psz_new(0x1c);if(child)child=BossOctoDiablo_State12ChargeSweepCtor(child);OV_VPTR_AT(self,0x60)=child;
child=psz_new(0x10);if(child)child=BossOctoDiablo_State13TentacleCmdCtor(child);OV_VPTR_AT(self,0x64)=child;
child=psz_new(0x1c);if(child)child=BossOctoDiablo_State14SlideAttackCtor(child);OV_VPTR_AT(self,0x68)=child;
child=psz_new(0x18);if(child)child=BossOctoDiablo_State15PhaseTransformCtor(child);OV_VPTR_AT(self,0x6c)=child;
child=psz_new(0x28);if(child)child=BossOctoDiablo_State16VortexSpinCtor(child);OV_VPTR_AT(self,0x70)=child;
child=psz_new(0x20);if(child)child=BossOctoDiablo_State17InkBurstCtor(child);OV_VPTR_AT(self,0x74)=child;
child=psz_new(0xc);if(child)child=BossOctoDiablo_State18RoarTauntCtor(child);OV_VPTR_AT(self,0x78)=child;
child=psz_new(0x18);if(child)child=BossOctoDiablo_State19DefeatCtor(child);OV_VPTR_AT(self,0x7c)=child;

Mem_FillZeroBytes(OV_OFF_PTR(self, 0xfc),0,8);OV_S32_AT(self,0x100)=-1;Mem_FillZeroBytes(OV_OFF_PTR(self, 0x104),0,8);OV_S32_AT(self,0x108)=-1;Mem_FillZeroBytes(OV_OFF_PTR(self, 0x10c),0,8);OV_S32_AT(self,0x110)=-1;
BossOctoDiablo_AiClearAggroTable(self);return self;}
