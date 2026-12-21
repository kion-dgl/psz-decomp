// FUN_overlay_12__0212d268 - readable. matched: src/ov012/FUN_overlay_12__0212d268.c
/* Look up a localized Collector UI string by bank and entry index. */
#define OV_SELF_0212D268
#include "psz_ov012_b.h"

void *CityFacB_CatalogMgr_LookupMsg(unsigned int arg_a, unsigned int arg_b) {
    char *ptr=g_CityFacB_CatalogMgrPtr;
    if(ptr)return TextTable_LookupEntry(ptr+236,arg_a,arg_b);
    return 0;
}
