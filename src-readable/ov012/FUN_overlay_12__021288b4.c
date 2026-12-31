// FUN_overlay_12__021288b4 - readable. matched: src/ov012/FUN_overlay_12__021288b4.c
/* Handle item selection from the Storage list and trigger error dialog on failure. */
#define OV_SELF_021288B4
#include "psz_ov012_b.h"

int CityFacB_StorageItemPanel_OnSelectItem(const char *record, int value, int blocked) {
    if (blocked) return 0;
    if (g_CityFacB_StorageItemPanelPtr) {
        if (CityFacB_StorageItemPanel_TransferItem(g_CityFacB_StorageItemPanelPtr, record, value)) {
            CityFacB_StorageItemPanel_RebuildList(g_CityFacB_StorageItemPanelPtr);
            *OV_S32PTR((g_CityFacB_StorageItemPanelPtr + 16)) = 0;
            return 1;
        }
        {
            char *panel = g_CityFacB_StorageItemPanelPtr;
            *OV_PTR(Tag *, (panel + 32)) = *OV_PTR(const Tag *, record);
            *OV_PTR(Tail *, (panel + 36)) = *OV_PTR(const Tail *, (record + 4));
        }
        *OV_S32PTR((g_CityFacB_StorageItemPanelPtr + 16)) = 1;
    }
    return 0;
}
