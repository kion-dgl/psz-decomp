// FUN_overlay_12__02131abc - readable. matched: src/ov012/FUN_overlay_12__02131abc.c
/* Unload all 8 facility UI sprite slots managed by the sprite manager. */
#define OV_SELF_02131ABC
#include "psz_ov012_c.h"

void CityFacC_SpriteMgr_UnloadAll(void)
{
    int idx;
    for(idx=0;idx<8;idx++) CityFacC_SpriteMgr_UnloadSlot(idx);
}
