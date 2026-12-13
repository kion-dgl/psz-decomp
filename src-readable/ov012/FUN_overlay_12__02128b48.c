// FUN_overlay_12__02128b48 - readable. matched: src/ov012/FUN_overlay_12__02128b48.c
/* Format the failed item's full name into the static notice buffer. */
#define OV_SELF_02128B48
#include "psz_ov012_b.h"

char * CityFacB_StorageItemPanel_FormatItemNotice(char *self, const char *format) {
    if(EquipItem_IsEmpty(self+32))return 0;
    if(ItemName_FormatFull(g_CityFacB_ItemNameScratchBuf,self+32,0)) {
        TextFmt_Printf(g_CityFacB_ItemNoticeScratchBuf,256,format,g_CityFacB_ItemNameScratchBuf);
        return g_CityFacB_ItemNoticeScratchBuf;
    }
    return 0;
}
