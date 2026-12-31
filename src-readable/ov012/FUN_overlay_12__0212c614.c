// FUN_overlay_12__0212c614 - readable. matched: src/ov012/FUN_overlay_12__0212c614.c
/* Reconfigure main BG3 screen/char base, clear BG3 VRAM, and clear BG1 screen. */
#define OV_SELF_0212C614
#include "psz_ov012_b.h"

void CityFacB_BgMgr_ConfigureBg3(unsigned int arg_a, unsigned int arg_b) {
    unsigned int *self=g_CityFacB_BgMgrPtr;
    if(self) {
        self[2]=arg_a;
        self[3]=arg_b;
        CityFacB_Hw_SetMainBg3Cnt(0,1,arg_a,arg_b);
        CityFacB_BgLayer_ClearVram(self);
        AT1_MI_CpuFillFast(0,G10_GxMainBg1ScrPtr(),2048);
    }
}
