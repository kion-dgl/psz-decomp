// FUN_overlay_12__0212b124 - readable. matched: src/ov012/FUN_overlay_12__0212b124.c
/* Update play-record Mag flags, start save-read, and schedule finish notice. */
#define OV_SELF_0212B124
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_ApplyAndSaveTrade(void) {
    int *self = g_CityFacB_TradeMgrPtr;
    if (self) {
        CityFacB_TradeMgr_RecordTradedMags(self);
        self[123] = SaveMgr_StartSlotRead(EquipBag_GetInstance());
        CityFacB_TradeMgr_ShowDialog(self, 0, 0, -1, 0, 0);
        *OV_PTR(Pair *, (self + 18)) = g_CityFacB_TradeStateHandlers[2];
        *OV_PTR(Pair *, (self + 20)) = g_CityFacB_TradeStateHandlers[4];
    }
}
