// FUN_overlay_4__0211fa28 - readable. matched: src/ov004/FUN_overlay_4__0211fa28.c
/* Zero action palette storage and initialize its three resource handles to -1. */
#define OV_SELF_0211FA28
#include "psz_ov004.h"

int *FieldHud_PaletteCtor(int *p)
{
    int i;
    p[0]=0;
    p[1]=-1;
    FbMem_ZeroBytes(p+2, 12);
    p[5]=0;
    p[6]=0;
    p[7]=-1;
    p[8]=0;
    p[9]=0;
    p[10]=-1;
    for (i=0; i<3; i++) p[2+i]=-1;
    return p;
}
