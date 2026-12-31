// FUN_overlay_4__02128090 - readable. matched: src/ov004/FUN_overlay_4__02128090.c
/* Initialize the technique menu, allocate two text canvases, and queue 2D resources. */
#define OV_SELF_02128090
#include "psz_ov004.h"

void *FieldHud_TechMenuCtor(int *self)
{
    FieldHudPathTriple paths;
    void *p;
    int i;
    self[0]=0;
    self[1]=0;
    self[2]=0;
    self[3]=0;
    self[4]=0;
    self[5]=0;
    self[6]=0;
    FbMem_ZeroBytes(self+7, 12);
    p=psz_new(60);
    if (p)p=PaletteFade_Ctor(p);
    self[0]=(int)p;
    p=psz_new(60);
    if (p)p=PaletteFade_Ctor(p);
    self[1]=(int)p;
    FieldHud_TechMenuInitCanvases(self);
    paths=g_FieldHud_TechMenuResPaths;
    for (i=0; i<3; i++) self[7+i]=Res2d_QueueAsyncCellAndChar(G2dResMgr_GetInstance(), paths.path[i], 2);
    StageAudio_PlayCue(0, 4, 0, 0, -1);
    return self;
}
