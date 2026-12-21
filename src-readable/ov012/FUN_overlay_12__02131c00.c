// FUN_overlay_12__02131c00 - readable. matched: src/ov012/FUN_overlay_12__02131c00.c
/* Load a named 2D sub-asset into a handle slot if it is currently unassigned. */
#define OV_SELF_02131C00
#include "psz_ov012_c.h"

void CityFacC_SpriteMgr_LoadAsset(int *obj, const void *name, int async)
{
    if(*obj==-1) {
        int mode=async?2:1;
        *obj=G10_GfxLoadSubAsset(G2dResMgr_GetInstance(),name,OV_VPTR(((unsigned int)g_CityFacC_SpriteCommonPalPath)),mode);
    }
}
