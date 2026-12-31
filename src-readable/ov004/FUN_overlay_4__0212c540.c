// FUN_overlay_4__0212c540 - readable. matched: src/ov004/FUN_overlay_4__0212c540.c
/* Construct the party member menu, allocate text canvas and BG layer, and play SFX. */
#define OV_SELF_0212C540
#include "psz_ov004.h"

void *FieldHud_PartyMenuCtor(int *self)
{
    void *p;
    self[0]=0;
    self[1]=0;
    self[2]=-1;
    self[3]=0;
    self[4]=0;
    self[5]=0;
    self[6]=-1;
    self[7]=0;
    self[8]=0;
    FbMem_ZeroBytes(self+9, 16);
    p=psz_new(60);
    if (p)p=PaletteFade_Ctor(p);
    OV_VPTR_AT(self, 0)=p;
    p=psz_new(4);
    if (p)p=G2dBgLayer_Ctor(p);
    OV_VPTR_AT(self, 4)=p;
    StageAudio_PlayCue(0, 4, 0, 0, -1);
    Mem_FillZeroBytes(self+9, 0, 16);
    return self;
}
