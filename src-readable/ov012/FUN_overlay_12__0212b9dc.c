// FUN_overlay_12__0212b9dc - readable. matched: src/ov012/FUN_overlay_12__0212b9dc.c
/* Handle A-button confirm on an offer slot, Meseta entry, or confirm/cancel button. */
#define OV_SELF_0212B9DC
#include "psz_ov012_b.h"

int CityFacB_TradeMgr_OnActionConfirm(int *self)
{
    int index, quantity, i;
    char *slot, *inventory, *player;
    Config7 options, menu;
    Config6 row, defaults;
    switch (self[110]) {
    case 0:
        index = CityFacB_TradeMgr_GetLocalOfferSlot(self);
        if (index == -1 || index < 0 || index >= 8) break;
        slot = OV_CPTR(self) + 112 + 20 * index;
        if (OV012B_EBOOL_NZ(!EquipItem_IsEmpty(slot))) {
            if (ItemSlot_HasQuantity(slot)) {
                if (index == 7) quantity = CityFacB_TradeInv_GetSaveRecord()[13];
                else quantity = G8Item_GetMesetaValue(G8ActionMgr_LookupEntry(CityFacB_TradeInv_GetPlayerBag(), *OV_S32PTR((slot + 16))));
                options = g_CityFacB_TradeMesetaPromptCfg;
                options.w[2] = quantity;
                options.w[4] = G8Item_GetMesetaValue(slot);
                CityFac_MesetaPrompt_Create(self, &options);
                if (g_CityFacB_MesetaPromptPtr) g_CityFacB_MesetaPromptPtr[15] = 1;
            } else {
                *OV_S32PTR((slot + 16)) = -1;
                BattleItemEntry_Clear(slot);
                CityFacB_TradeMgr_ResetReadyState(self);
                CityFacB_TradeNet_SendOfferSlot(self, index);
            }
            return 1;
        }
        menu = g_CityFacB_TradeOfferListCfg;
        CityFacB_TextMgr_ClearMain();
        CityFac_ItemList_Create(self, &menu, 0, 0, 0);
        inventory = CityFacB_TradeInv_GetPlayerBag();
        player = CityFacB_TradeInv_GetEquipMgr();
        {
            int cnt = *OV_S16PTR((inventory + 8));
            i = 0;
            defaults = g_CityFacB_TradeItemEntryDefaults;
            for (; i < cnt; i++) {
                void *item = G8ActionMgr_LookupEntry(inventory, i);
                if (!EquipItem_IsEmpty(item) && CityFacB_TradeOfferTable_FindByBagIdx(self + 28, i) == -1) {
                    row = defaults;
                    row.w[0] = i;
                    row.w[1] = (i >= 0 && i < *OV_S16PTR((player + 12))) ? OV_BOOL_TEST((*OV_PTR(unsigned **, (player + 8)))[i] != 0) : 0;
                    CityFac_ItemList_AddEntry(item, &row);
                }
            }
        }
        return 1;
    case 1:
        CityFacB_TradeMgr_ShowDialog(self, 7, 3, 1, CityFacB_TradeMgr_CommitOfferClick, CityFac_Trade_CommitCb);
        self[124] = 1;
        return 1;
    case 2:
        CityFacB_TradeMgr_ShowDialog(self, 8, 3, 1, CityFacB_TradeMgr_CancelAndClose, 0);
        return 1;
    }
    StageAudio_PlayCue(0, 5, 0, 0, -1);
    return 0;
}
