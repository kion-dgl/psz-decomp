// FUN_overlay_12__0212a694 - readable. matched: src/ov012/FUN_overlay_12__0212a694.c
/* Tear down the trade manager, release UI singletons, and free snapshots. */
#define OV_SELF_0212A694
#include "psz_ov012_b.h"

void *CityFacB_TradeMgr_Dtor(char *obj) {
    *OV_U32PTR(obj)=OV012B_SYM_U32(g_CityFacB_TradeMgrVtbl);
    QuestBanner_DestroyGlobal();
    CityFacB_TradeOverlayFlag_Free();
    CityFac_GfxBank_Destroy();
    CityFacB_TextMgr_Destroy();
    CityFacB_BgMgr_Destroy();
    if(g_CityFacB_TradeMgrPtr==obj)g_CityFacB_TradeMgrPtr=0;
    CityFac_UiInput_SetBlocked(1);
    CityFacB_TradeBackup_FreeBuf(obj+504);
    TextTable_Dtor(obj+92);
    CityFac_Task_Dtor(obj);
    return obj;
}
