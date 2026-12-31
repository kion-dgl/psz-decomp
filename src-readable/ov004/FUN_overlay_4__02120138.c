// FUN_overlay_4__02120138 - readable. matched: src/ov004/FUN_overlay_4__02120138.c
/* Release all three action palette 2D resource handles and clear its counter. */
#define OV_SELF_02120138
#include "psz_ov004.h"

void FieldHud_PaletteReleaseRes(int *p)
{
    int i;
    p[1]=-1;
    for (i=0; i<3; i++) if (p[2+i]!=-1)G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), p+2+i);
    p[9]=0;
}
