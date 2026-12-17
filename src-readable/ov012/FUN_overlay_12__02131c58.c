// FUN_overlay_12__02131c58 - readable. matched: src/ov012/FUN_overlay_12__02131c58.c
/* Apply default cell attribute patches to the common facility UI sprite bank when ready. */
#define OV_SELF_02131C58
#include "psz_ov012_c.h"

void CityFacC_SpriteMgr_ApplyCommonCells(void)
{
    int cur_handle=CityFacC_SpriteMgr_GetHandle(4);
    if(G2dResMgr_IsSlotReady(G2dResMgr_GetInstance(),cur_handle))CityFacC_SpriteMgr_PatchCellList(OV_VPTR(((unsigned int)g_CityFacC_CommonCellPatchList)),6);
}
