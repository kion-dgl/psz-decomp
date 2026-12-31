// FUN_overlay_12__0212c2e8 - readable. matched: src/ov012/FUN_overlay_12__0212c2e8.c
/* Clear the confirmation dialog screen rect and destroy its base task. */
#define OV_SELF_0212C2E8
#include "psz_ov012_b.h"

void *CityFacB_ConfirmDlg_Dtor(unsigned int *ctx) {
    ctx[0]=OV012B_SYM_U32(g_CityFacB_ConfirmDlgVtbl);
    CityFacB_TextMgr_FillMainRect(40,53,177,89);
    CityFac_Task_Dtor(ctx);
    return ctx;
}
