// FUN_overlay_12__0212ab50 - readable. matched: src/ov012/FUN_overlay_12__0212ab50.c
/* Dispatch save/commit or rollback dialogs based on finalization flags. */
#define OV_SELF_0212AB50
#include "psz_ov012_b.h"

static inline int has_flag(int *self, int idx)
{
    return !!self[idx];
}

int CityFacB_TradeMgr_CheckFinalizeFlags(int *self)
{
    int message;
    if (OV012B_IS_NZ(has_flag(self, 115))) {
        CityFacB_TradeMgr_ClearHandlers(self);
        CityFacB_TradeMgr_ShowDialog(self, 5, 1, -1, CityFacB_TradeMgr_RollbackAndSaveA, 0);
        return 1;
    }
    if (OV012B_IS_NZ(has_flag(self, 114))) {
        if (CityFacB_TradeMgr_ApplyPartnerOffer(self)) {
            CityFacB_TradeMgr_ClearHandlers(self);
            CityFacB_TradeMgr_ShowDialog(self, 3, 1, -1, CityFacB_TradeMgr_ApplyAndSaveTrade, 0);
        } else {
            CityFacB_TradeMgr_ClearHandlers(self);
            CityFacB_TradeMgr_ShowDialog(self, 15, 1, -1, CityFacB_TradeMgr_RollbackAndSaveB, 0);
        }
        return 1;
    }
    if (OV012B_IS_NZ(has_flag(self, 121))) {
        CityFacB_TradeMgr_ClearHandlers(self);
        CityFacB_TradeMgr_ShowDialog(self, 24, 1, -1, CityFacB_TradeMgr_RollbackAndSaveA, 0);
        return 1;
    }
    if (OV012B_IS_NZ(has_flag(self, 116)) || OV012B_IS_NZ(has_flag(self, 118))) {
        message = OV012B_IS_NZ(has_flag(self, 118)) ? 12 : 10;
        CityFacB_TradeMgr_ClearHandlers(self);
        CityFacB_TradeMgr_ShowDialog(self, message, 1, -1, CityFacB_TradeMgr_RollbackAndSaveB, 0);
        return 1;
    }
    if (OV012B_IS_NZ(has_flag(self, 119))) {
        CityFacB_TradeMgr_ClearHandlers(self);
        CityFacB_TradeMgr_ShowDialog(self, 16, 1, -1, CityFacB_TradeMgr_RollbackAndSaveB, 0);
        return 1;
    }
    if (OV012B_IS_NZ(has_flag(self, 122))) {
        CityFacB_TradeMgr_ClearHandlers(self);
        CityFacB_TradeMgr_ShowDialog(self, 18, 1, -1, CityFacB_TradeMgr_RollbackAndSaveB, 0);
        CityFacB_TradeNet_SendCancel(self);
        return 1;
    }
    return 0;
}
