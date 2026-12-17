// FUN_overlay_12__0212ae08 - readable. matched: src/ov012/FUN_overlay_12__0212ae08.c
/* Validate local/remote offers on confirm click and initiate save or ready. */
#define OV_SELF_0212AE08
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_CommitOfferClick(void)
{
    int *self = g_CityFacB_TradeMgrPtr;
    if (!self) return;
    if (OV012B_EBOOL_NZ(self[115])) return;
    if (CityFacB_TradeMgr_RemoveLocalOffer(self)) {
        if (OV012B_EBOOL_NZ(self[114])) {
            if (CityFacB_TradeMgr_ApplyPartnerOffer(self)) {
                CityFacB_TradeMgr_RecordTradedMags(self);
                self[123] = SaveMgr_StartSlotRead(EquipBag_GetInstance());
                CityFacB_TradeMgr_ShowDialog(self, 0, 0, -1, 0, 0);
                *OV_PTR(Pair *, (self + 18)) = g_CityFacB_TradeStateHandlers[9];
                *OV_PTR(Pair *, (self + 20)) = g_CityFacB_TradeStateHandlers[8];
            } else {
                CityFacB_TradeMgr_ClearHandlers(self);
                CityFacB_TradeMgr_ShowDialog(self, 15, 1, -1, CityFacB_TradeMgr_RollbackAndSaveB, 0);
                CityFacB_TradeNet_SendReady(self);
            }
        } else {
            if (CityFacB_TradeMgr_CanAcceptPartnerOffer(self)) {
                self[123] = SaveMgr_StartSlotRead(EquipBag_GetInstance());
                CityFacB_TradeMgr_ShowDialog(self, 0, 0, -1, 0, 0);
                *OV_PTR(Pair *, (self + 18)) = g_CityFacB_TradeStateHandlers[7];
                *OV_PTR(Pair *, (self + 20)) = g_CityFacB_TradeStateHandlers[0];
            } else {
                CityFacB_TradeMgr_ClearHandlers(self);
                CityFacB_TradeMgr_ShowDialog(self, 15, 1, -1, CityFacB_TradeMgr_RollbackAndSaveB, 0);
                CityFacB_TradeNet_SendReady(self);
            }
        }
    } else
        self[122] = 1;
}
