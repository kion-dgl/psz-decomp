// FUN_overlay_12__0212d9b8 - readable. matched: src/ov012/FUN_overlay_12__0212d9b8.c
/* Destroy the unlock notification popup and free its heap allocation. */
#define OV_SELF_0212D9B8
#include "psz_ov012_b.h"

void * CityFacB_UnlockPopup_Delete(int *self) {
    self[0]=OV012B_SYM_U32(g_CityFacB_UnlockPopupVtbl);
    TaskList_DestroyAll(self);
    CityFacB_TextMgr_FillMainRect(40,53,177,89);
    CityFac_Task_Dtor(self);
    psz_free_secondary(self);
    return self;
}
