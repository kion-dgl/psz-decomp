// FUN_overlay_12__0212d288 - readable. matched: src/ov012/FUN_overlay_12__0212d288.c
/* Look up a Collector string, falling back to the global text manager. */
#define OV_SELF_0212D288
#include "psz_ov012_b.h"

void *CityFacB_CatalogMgr_LookupGlobalOrLocal(unsigned int selector) {
    if(selector==63)return CityFacB_CatalogMgr_LookupMsg(0,22);
    return G9TextMgr_GetString(g_Arm9_TextMgrPtr,selector);
}
