// FUN_overlay_12__02131b48 - readable. matched: src/ov012/FUN_overlay_12__02131b48.c
/* Load the shared indexed palette resource for facility UI sprites if not yet loaded. */
#define OV_SELF_02131B48
#include "psz_ov012_c.h"

void CityFacC_SpriteMgr_LoadPalette(unsigned int *obj)
{
    if(!obj[1]) {
        int mode=obj[0]?2:1;
        Res2d_LoadIndexedPalette(G2dResMgr_GetInstance(),OV_VPTR(((unsigned int)g_CityFacC_SpriteCommonPalPath)),mode);
    }
}
