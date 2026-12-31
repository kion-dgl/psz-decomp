// FUN_overlay_12__0212a6e8 - readable. matched: src/ov012/FUN_overlay_12__0212a6e8.c
/* Destroy the trade session manager and release its heap memory. */
#define OV_SELF_0212A6E8
#include "psz_ov012_b.h"

void *CityFacB_TradeMgr_Delete(char *obj) {
    *OV_U32PTR(obj)=OV012B_SYM_U32(g_CityFacB_TradeMgrVtbl);
    QuestBanner_DestroyGlobal();
    CityFacB_TradeOverlayFlag_Free();
    CityFac_GfxBank_Destroy();
    CityFacB_TextMgr_Destroy();
    CityFacB_BgMgr_Destroy();
    if(*OV012B_VPPTR(g_CityFacB_TradeMgrPtr)==obj)*OV012B_VPPTR(g_CityFacB_TradeMgrPtr)=0;
    CityFac_UiInput_SetBlocked(1);
    CityFacB_TradeBackup_FreeBuf(obj+504);
    TextTable_Dtor(obj+92);
    CityFac_Task_Dtor(obj);
    psz_free_secondary(obj);
    return obj;
}
