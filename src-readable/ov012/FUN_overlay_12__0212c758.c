// FUN_overlay_12__0212c758 - readable. matched: src/ov012/FUN_overlay_12__0212c758.c
/* Construct the facility BG manager and configure main/sub BG1 and BG3. */
#define OV_SELF_0212C758
#include "psz_ov012_b.h"

void *CityFacB_BgMgr_Ctor(char *obj) {
    CityFacB_BgLayer_Ctor(obj,3,1,4,1);
    CityFacB_BgLayer_Ctor(obj+20,7,1,4,2);
    G2_SetVisiblePlaneMask(10);
    G8Audio_ConfigureMode(8);
    CityFacB_Hw_SetMainBg1Cnt(0,0,0,1,0);
    CityFacB_Hw_SetMainBg3Cnt(0,1,1,4);
    CityFacB_Hw_SetSubBg3Cnt(0,1,1,4);
    return obj;
}
