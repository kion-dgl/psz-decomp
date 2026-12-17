// FUN_overlay_12__0212b000 - readable. matched: src/ov012/FUN_overlay_12__0212b000.c
/* Enter the final commit state and open the final confirmation dialog. */
#define OV_SELF_0212B000
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_EnterFinalize(void) {
    int *self = g_CityFacB_TradeMgrPtr;
    if (self) {
        CityFacB_TradeMgr_ClearHandlers(self);
        self[16] = 3;
        CityFacB_TradeMgr_ShowDialog(self, 2, 0, -1, 0, CityFac_Trade_CancelCommitCb);
        *OV_PTR(Pair *, (self + 18)) = *OV_PTR(Pair *, (g_CityFacB_TradeStateHandlers + 40));
        *OV_PTR(Pair *, (self + 20)) = g_Arm9_NullMemberPtr;
    }
}
