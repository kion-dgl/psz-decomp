// FUN_overlay_12__0212a7f8 - readable. matched: src/ov012/FUN_overlay_12__0212a7f8.c
/* Look up a trade UI string by index from the manager's message table. */
#define OV_SELF_0212A7F8
#include "psz_ov012_b.h"

void *CityFacB_TradeMgr_LookupMsg(unsigned int index) {
    char *ptr=g_CityFacB_TradeMgrPtr;
    if(ptr)return TextTable_LookupEntry(ptr+92,0,index);
    return 0;
}
