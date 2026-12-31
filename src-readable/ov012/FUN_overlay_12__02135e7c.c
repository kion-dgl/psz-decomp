// FUN_overlay_12__02135e7c - readable. matched: src/ov012/FUN_overlay_12__02135e7c.c
/* Populate the Photon Collector list with exchangeable photon/collector items from inventory. */
#define OV_SELF_02135E7C
#include "psz_ov012_c.h"

void CityFacC_PhotonColl_PopulateList(char *self)
{
    const char *message;
    int idx;
    char *cur_inventory = EquipBag_GetInstance() + 16;
    Rec24 record;
    Rec24 tmpl;
    u8 cur_header[4];
    int cur_count = 0;
    int cur_capacity;
    idx = 0;
    tmpl = g_CityFacC_PhotonCollAuxTemplate;
    for (; idx < 17; idx++) {
        int index;
        CityFacC_PhotonColl_BuildItemKey(cur_header, idx);
        index = ItemBag_FindByKey(cur_inventory, cur_header);
        if (index != -1) {
            void *item = G8ActionMgr_LookupEntry(cur_inventory, index);
            if (G8Item_GetMesetaValue(item) > 0) {
                record = tmpl;
                record.w[0] = (unsigned)index;
                record.w[5] = g_CityFacC_PhotonExchangeTable[idx].price;
                CityFacC_ShopList_AddEntryGlobal(item, &record);
                cur_count++;
            }
        }
    }
    cur_capacity = *OV012C_S16PTR((cur_inventory + 8));
    message = 0;
    if (ItemBag_CountOccupied(cur_inventory) >= cur_capacity)
        message = CityFacC_ShopMsg_LookupShopText(self + 8, 3, 4);
    else if (cur_count == 0)
        message = CityFacC_ShopMsg_LookupShopText(self + 8, 3, 5);
    if (message) {
        CityFacC_ShopUi_OpenDialog(self + 12, message, 0, 2, CityFacC_PhotonColl_OnResultClose, 0, 2, 0);
        StageAudio_PlayCue(0, 5, 0, 0, -1);
    }
}
