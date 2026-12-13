// FUN_overlay_7__0211fbf4 - readable. matched: src/ov007/FUN_overlay_7__0211fbf4.c
/* Reset main BG1 control, clear main BG3 screen and character VRAM, and purge sprite bank 1. */
#define OV_SELF_0211FBF4
#include "psz_ov007.h"

void ResultScreen_ActionMenuCleanupGfx(ResultScreenGfxOwner *owner)
{
    unsigned int clear_size;
    void *vram_buf;

    ResultScreen_SetMainBg1Control(0, 1, 0, 1, 0);
    clear_size = owner->vram_info->bg3_scr_size;
    vram_buf = G2_GetBG3ScrPtr();
    AT1_MI_CpuFillFast(0, vram_buf, clear_size);
    clear_size = owner->vram_info->bg3_chr_size;
    vram_buf = G10_GxMainBg3CharPtr();
    AT1_MI_CpuFillFast(0, vram_buf, clear_size);
    SpriteBank_PurgeKey(G2dResMgr_GetInstance(), 1);
}
