// FUN_overlay_12__0212b0d4 - readable. matched: src/ov012/FUN_overlay_12__0212b0d4.c
/* Restore backed-up inventory, start save-read, and schedule retry notice. */
#define OV_SELF_0212B0D4
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_RollbackAndSaveB(void) {
    int *ptr = g_CityFacB_TradeMgrPtr;
    if (ptr) {
        CityFacB_TradeMgr_RestoreBackupInv(ptr);
        ptr[123] = SaveMgr_StartSlotRead(EquipBag_GetInstance());
        CityFacB_TradeMgr_ShowDialog(ptr, 0, 0, -1, 0, 0);
        *OV_PTR(Pair *, (ptr + 18)) = g_CityFacB_TradeStateHandlers[12];
        *OV_PTR(Pair *, (ptr + 20)) = g_CityFacB_TradeStateHandlers[1];
    }
}
