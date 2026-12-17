// FUN_overlay_12__021208c0 - readable. matched: src/ov012/FUN_overlay_12__021208c0.c
/* Reset BG control registers and zero main/sub BG tile and screen VRAM. */
#define OV_SELF_021208C0
#define OV012A_V_AT1_MI_CPUFILLFAST_1
#define OV012A_ARM_AT1_MI_CPUFILLFAST
#include "psz_ov012_a.h"

void CityFacA_GuildBgClearVram(unsigned char **self) {
    unsigned int size;
    CityFacA_SetMainBg1Control(0, 1, 0, 1, 0);
    CityFacA_SetSubBg3Control(0, 1, 16, 5);
    AT1_MI_CpuFillFast(0, OV_VPTR(0x05000000), 512);
    size = OV012A_VOL_DEREF_U32(self[0] + 80);
    AT1_MI_CpuFillFast(0, G2_GetBG3ScrPtr(), size);
    size = OV012A_VOL_DEREF_U32(self[0] + 84);
    AT1_MI_CpuFillFast(0, G10_GxMainBg3CharPtr(), size);
    size = OV012A_VOL_DEREF_U32(self[1] + 80);
    AT1_MI_CpuFillFast(0, G2_GetBG0CharPtr(), size);
    size = OV012A_VOL_DEREF_U32(self[1] + 84);
    AT1_MI_CpuFillFast(0, G2_GetBG0ScrPtr(), size);
}
