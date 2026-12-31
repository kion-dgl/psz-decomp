// FUN_overlay_21__02199d70 - readable. matched: src/ov021/FUN_overlay_21__02199d70.c
/* Destroy all 20 owned Boss AI states, run base destructor, and free the host. */
#define OV_SELF_02199D70
#include "psz_ov021.h"

void *BossOctoDiablo_AiDeletingDtor(void *self)
{
    *(void **)self=g_BossOctoDiablo_AiHostVtable;
    if(OV021_VOBJ_AT(self, 0x7c)){BossOcto_DestroyVirtualSlot4(OV021_VOBJ_AT(self, 0x7c));OV021_VOBJ_AT(self, 0x7c)=0;}
    if(OV021_VOBJ_AT(self, 0x38)){BossOcto_DestroyVirtualSlot4(OV021_VOBJ_AT(self, 0x38));OV021_VOBJ_AT(self, 0x38)=0;}
    if(OV021_VOBJ_AT(self, 0x3c)){BossOcto_DestroyVirtualSlot4(OV021_VOBJ_AT(self, 0x3c));OV021_VOBJ_AT(self, 0x3c)=0;}
    if(OV021_VOBJ_AT(self, 0x40)){BossOcto_DestroyVirtualSlot4(OV021_VOBJ_AT(self, 0x40));OV021_VOBJ_AT(self, 0x40)=0;}
    if(OV021_VOBJ_AT(self, 0x44)){BossOcto_DestroyVirtualSlot4(OV021_VOBJ_AT(self, 0x44));OV021_VOBJ_AT(self, 0x44)=0;}
    if(OV021_VOBJ_AT(self, 0x48)){BossOcto_DestroyVirtualSlot4(OV021_VOBJ_AT(self, 0x48));OV021_VOBJ_AT(self, 0x48)=0;}
    if(OV021_VOBJ_AT(self, 0x4c)){BossOcto_DestroyVirtualSlot4(OV021_VOBJ_AT(self, 0x4c));OV021_VOBJ_AT(self, 0x4c)=0;}
    if(OV021_VOBJ_AT(self, 0x50)){BossOcto_DestroyVirtualSlot4(OV021_VOBJ_AT(self, 0x50));OV021_VOBJ_AT(self, 0x50)=0;}
    if(OV021_VOBJ_AT(self, 0x54)){BossOcto_DestroyVirtualSlot4(OV021_VOBJ_AT(self, 0x54));OV021_VOBJ_AT(self, 0x54)=0;}
    if(OV021_VOBJ_AT(self, 0x58)){BossOcto_DestroyVirtualSlot4(OV021_VOBJ_AT(self, 0x58));OV021_VOBJ_AT(self, 0x58)=0;}
    if(OV021_VOBJ_AT(self, 0x5c)){BossOcto_DestroyVirtualSlot4(OV021_VOBJ_AT(self, 0x5c));OV021_VOBJ_AT(self, 0x5c)=0;}
    if(OV021_VOBJ_AT(self, 0x60)){BossOcto_DestroyVirtualSlot4(OV021_VOBJ_AT(self, 0x60));OV021_VOBJ_AT(self, 0x60)=0;}
    if(OV021_VOBJ_AT(self, 0x64)){BossOcto_DestroyVirtualSlot4(OV021_VOBJ_AT(self, 0x64));OV021_VOBJ_AT(self, 0x64)=0;}
    if(OV021_VOBJ_AT(self, 0x68)){BossOcto_DestroyVirtualSlot4(OV021_VOBJ_AT(self, 0x68));OV021_VOBJ_AT(self, 0x68)=0;}
    if(OV021_VOBJ_AT(self, 0x6c)){BossOcto_DestroyVirtualSlot4(OV021_VOBJ_AT(self, 0x6c));OV021_VOBJ_AT(self, 0x6c)=0;}
    if(OV021_VOBJ_AT(self, 0x70)){BossOcto_DestroyVirtualSlot4(OV021_VOBJ_AT(self, 0x70));OV021_VOBJ_AT(self, 0x70)=0;}
    if(OV021_VOBJ_AT(self, 0x74)){BossOcto_DestroyVirtualSlot4(OV021_VOBJ_AT(self, 0x74));OV021_VOBJ_AT(self, 0x74)=0;}
    if(OV021_VOBJ_AT(self, 0x78)){BossOcto_DestroyVirtualSlot4(OV021_VOBJ_AT(self, 0x78));OV021_VOBJ_AT(self, 0x78)=0;}
    if(OV021_VOBJ_AT(self, 0x34)){BossOcto_DestroyVirtualSlot4(OV021_VOBJ_AT(self, 0x34));OV021_VOBJ_AT(self, 0x34)=0;}
    if(OV021_VOBJ_AT(self, 0x30)){BossOcto_DestroyVirtualSlot4(OV021_VOBJ_AT(self, 0x30));OV021_VOBJ_AT(self, 0x30)=0;}
    StageStateHost_DtorB(self);
    psz_delete(self);
    return self;
}
