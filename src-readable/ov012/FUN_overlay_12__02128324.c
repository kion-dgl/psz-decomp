// FUN_overlay_12__02128324 - readable. matched: src/ov012/FUN_overlay_12__02128324.c
/* Flag the active item-list view for a pending layout refresh. */
#define OV_SELF_02128324
#include "psz_ov012_b.h"

unsigned int CityFacB_ItemList_RequestRefresh(void) {
    char *object=*OV012B_CPPPTR(OV012B_SYM_U32(g_CityFacB_ItemListViewPtr));
    if(object) {
        *OV_U32PTR((object+ 136))=1;
        return 1;
    }
    return OV012B_SYM_U32(g_CityFacB_ItemListViewPtr);
}
