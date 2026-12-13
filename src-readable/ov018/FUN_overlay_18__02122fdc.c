// FUN_overlay_18__02122fdc - readable. matched: src/ov018/FUN_overlay_18__02122fdc.c
/* Zero main BG3 screen and character VRAM and purge main-engine sprite banks 0 and 1. */
#define OV_SELF_02122FDC
#define OV018_ARM_BG3_FILL
#include "psz_ov018.h"

void WirelessMenu_StageReleaseVram(void **stage)
{
    void *bg_ctx;
    unsigned int byte_len;
    void *vram_ptr;
    bg_ctx = stage[1];
    byte_len = OV_PTR(unsigned int *, bg_ctx)[20];
    vram_ptr = G2_GetBG3ScrPtr();
    AT1_MI_CpuFillFast(0, vram_ptr, byte_len);
    bg_ctx = stage[1];
    byte_len = OV_PTR(unsigned int *, bg_ctx)[21];
    vram_ptr = G10_GxMainBg3CharPtr();
    AT1_MI_CpuFillFast(0, vram_ptr, byte_len);
    SpriteBank_PurgeKey(G2dResMgr_GetInstance(), 1);
    SpriteBank_PurgeKey(G2dResMgr_GetInstance(), 0);
}
