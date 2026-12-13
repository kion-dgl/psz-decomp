// FUN_overlay_4__0212bd1c - readable. matched: src/ov004/FUN_overlay_4__0212bd1c.c
/* Construct the quest info panel, allocate two text canvases, and queue 2D sprites. */
#define OV_SELF_0212BD1C
#include "psz_ov004.h"

void *FieldHud_QuestInfoCtor(int *self)
{
    int i;
    void *p;
    self[0]=0;
    self[1]=0;
    FbMem_ZeroBytes(self+2, 16);
    self[6]=0;
    self[7]=-1;
    self[8]=0;
    self[9]=0;
    self[10]=0;
    self[11]=0;
    self[12]=0;
    for (i=1; i<4; i++) self[2+i]=0;
    self[2]=1;
    p=psz_new(60);
    if (p)p=PaletteFade_Ctor(p);
    OV_VPTR_AT(self, 0)=p;
    p=psz_new(60);
    if (p)p=PaletteFade_Ctor(p);
    OV_VPTR_AT(self, 4)=p;
    FieldHud_QuestInfoInitCanvases(self);
    self[7]=Res2d_QueueAsyncCellAndChar(G2dResMgr_GetInstance(), g_FieldHud_QuestInfoResPath, 2);
    StageAudio_PlayCue(0, 4, 0, 0, -1);
    return self;
}
