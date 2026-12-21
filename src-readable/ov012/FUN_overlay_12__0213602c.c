// FUN_overlay_12__0213602c - readable. matched: src/ov012/FUN_overlay_12__0213602c.c
/* Verify exchange table eligibility, held quantity, and output item for a trade slot. */
#define OV_SELF_0213602C
#include "psz_ov012_c.h"

int CityFacC_PhotonColl_ValidateExchange(ItemCode *input, unsigned unused_ctx, int *price, u8 *out)
{
    ItemCode code = *input;
    ItemCode base;
    u8 cur_item[16];
    int cur_ok, cur_index, cur_value;
    char *cur_profile;
    if ((int)code.b[2] >= 19 && (int)code.b[2] <= 35) {
        CityFacC_PhotonColl_BuildItemKey(&base, 0);
        code.b[2] = 19;
        if (G8ItemKey_Hash(&base) == G8ItemKey_Hash(&code))
            cur_ok = 1;
        else
            cur_ok = 0;
    } else
        cur_ok = 0;
    if (!cur_ok)
        return 0;
    cur_index = (int)input->b[2] - 19;
    if (cur_index < 0 || cur_index >= 17)
        return 0;
    cur_value = g_CityFacC_PhotonExchangeTable[cur_index].price;
    *price = cur_value;
    cur_profile = SaveMgr_GetActiveRecord(EquipBag_GetInstance()) + 44;
    if (cur_value <= 0 || *OV012C_S32PTR((cur_profile + 8))< cur_value)
        return 0;
    BattleItemEntry_Clear(cur_item);
    ItemIdKey_Copy(cur_item, g_CityFacC_PhotonExchangeTable[cur_index].item);
    if (!ItemBag_HasItem(EquipBag_GetInstance() + 16, cur_item))
        return 0;
    ItemIdKey_Copy(out, cur_item);
    return 1;
}
