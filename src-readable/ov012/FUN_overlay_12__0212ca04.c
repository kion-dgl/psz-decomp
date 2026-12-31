// FUN_overlay_12__0212ca04 - readable. matched: src/ov012/FUN_overlay_12__0212ca04.c
/* Clear the secondary text canvas and zero sub BG1 screen RAM. */
#define OV_SELF_0212CA04
#include "psz_ov012_b.h"

void CityFacB_TextMgr_ClearSubAndVram(void) {
    char *ptr=g_CityFacB_TextMgrPtr;
    if(ptr) {
        TextBoxCanvas_ClearSurface(ptr+64,0);
        AT1_MI_CpuFillFast(0,G10_GxSubBg1ScrPtr(),2048);
    }
}
