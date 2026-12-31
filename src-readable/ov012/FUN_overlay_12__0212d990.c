// FUN_overlay_12__0212d990 - readable. matched: src/ov012/FUN_overlay_12__0212d990.c
/* Destroy child tasks, clear the popup text rect, and tear down base task. */
#define OV_SELF_0212D990
#include "psz_ov012_b.h"

void *CityFacB_UnlockPopup_Dtor(unsigned int *ctx) {
    ctx[0]=OV012B_SYM_U32(g_CityFacB_UnlockPopupVtbl);
    TaskList_DestroyAll(ctx);
    CityFacB_TextMgr_FillMainRect(40,53,177,89);
    CityFac_Task_Dtor(ctx);
    return ctx;
}
