// FUN_overlay_12__0212c6b4 - readable. matched: src/ov012/FUN_overlay_12__0212c6b4.c
/* Load a 2D background resource synchronously into the sub BG3 layer. */
#define OV_SELF_0212C6B4
#include "psz_ov012_b.h"

void CityFacB_BgMgr_LoadSubBg3(unsigned int value) {
    char *object=g_CityFacB_BgMgrPtr;
    if(object) CityFacB_BgLayer_LoadSync(object+20,value);
}
