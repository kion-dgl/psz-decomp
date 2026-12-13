// FUN_overlay_22__0219b0e8 - readable. matched: src/ov022/FUN_overlay_22__0219b0e8.c
/* Construct the Mobius sub-actor, clearing its 3 effect handles and initial colliders. */
#define OV_SELF_0219B0E8
#include "psz_ov022.h"

void * BossMech_MobiusCtor(int *self,void *owner,void *data,void *record) { int value,kind;BossMech_SubBaseCtor(self,owner,data,record);self[0]=((unsigned int)g_BossMech_MobiusVtable);
BossMech_MobiusCmdInit(OV_OFF_PTR(self, 0x5a));
value=g_InvalidPropHandle;self[24]=value;self[25]=value;self[26]=value;
OV_S8_AT(self, 0x6c)=0;OV_S16_AT(self, 0x6e)=0;
BossMech_SubSetVisible(self,1);BossMech_SubSetHitFlags(self,0);
kind=BossMech_SubGetBossKind(self);if(kind!=0x3f && kind==0x41)BossMech_SubSetCollidersActive(self,0);
return self; }
