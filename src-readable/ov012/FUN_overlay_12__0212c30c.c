// FUN_overlay_12__0212c30c - readable. matched: src/ov012/FUN_overlay_12__0212c30c.c
/* Destroy the confirmation dialog task and free its heap allocation. */
#define OV_SELF_0212C30C
#include "psz_ov012_b.h"

void *CityFacB_ConfirmDlg_Delete(unsigned int *ctx) {
    ctx[0]=OV012B_SYM_U32(g_CityFacB_ConfirmDlgVtbl);
    CityFacB_TextMgr_FillMainRect(40,53,177,89);
    CityFac_Task_Dtor(ctx);
    psz_free_secondary(ctx);
    return ctx;
}
