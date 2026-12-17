// FUN_overlay_12__0213617c - readable. matched: src/ov012/FUN_overlay_12__0213617c.c
/* Consume the trade-in item, grant the generated collector reward item, and show result text. */
#define OV_SELF_0213617C
#include "psz_ov012_c.h"

int CityFacC_PhotonColl_ExecuteExchange(char *self)
{
    char *cur_inventory = EquipBag_GetInstance() + 16, *profile;
    int cur_index = ItemBag_FindByKey(cur_inventory, self + 16);
    Item16 item;
    char cur_name[28];
    const char *format;
    if (cur_index == -1) return 0;
    if (!Inventory_SetSlotCountV3(cur_inventory, cur_index, 1)) return 0;
    profile = SaveMgr_GetActiveRecord(EquipBag_GetInstance()) + 44;
    *OV012C_U32PTR((profile + 8))-= *OV012C_U32PTR((self + 24));
    StageAudio_PlayCue(5, 3, 0, 0, -1);
    BattleItemEntry_Clear(&item);
    ItemIdKey_Copy(&item, self + 20);
    CityFacC_ShopStock_SetLootOverride(8, 1);
    ItemDesc_ApplyExtraMod(&item, 0);
    CityFacC_ShopStock_ClearLootOverride();
    if (G8Inventory_AddItem(cur_inventory, &item, 0) == -1) return 0;
    format = CityFacC_ShopMsg_LookupShopText(self + 8, 3, 6);
    if (!ItemName_FormatFull(cur_name, &item, 1)) cur_name[0] = 0;
    CityFacC_ShopUi_OpenDialog(OV012C_S32PTR((self + 12)), format, (unsigned)cur_name, 1, (unsigned)CityFacC_PhotonColl_FinishExchange, 0, 0, 0);
    *(Head4 *)(self + 28) = item.head;
    *(Tail12 *)(self + 32) = item.tail;
    return 1;
}
