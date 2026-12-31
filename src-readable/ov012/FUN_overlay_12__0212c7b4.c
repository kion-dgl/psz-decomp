// FUN_overlay_12__0212c7b4 - readable. matched: src/ov012/FUN_overlay_12__0212c7b4.c
/* Clear main BG3 screen and character VRAM when the BG layer is ready. */
#define OV_SELF_0212C7B4
#include "psz_ov012_b.h"

void CityFacB_BgLayer_ClearVram(void **self) {
    if (CityFacB_BgLayer_IsReady(self)) {
        void *owner;
        unsigned int size;
        void *buffer;
        owner = self[0]; size = (OV_U32PTR(owner))[20]; buffer = G2_GetBG3ScrPtr(); AT1_MI_CpuFillFast(0, buffer, size);
        owner = self[0]; size = (OV_U32PTR(owner))[21]; buffer = G10_GxMainBg3CharPtr(); AT1_MI_CpuFillFast(0, buffer, size);
    }
}
