// FUN_overlay_11__02122c14 - readable. matched: src/ov011/FUN_overlay_11__02122c14.c
/* Clear main BG3 screen and character VRAM and purge main-screen 2D sprite banks. */
#define OV_SELF_02122C14
#define OV011_ARM_GX_MAIN_BG3
#define OV011_ARM_CPU_FILL_FAST
#include "psz_ov011.h"

void CharCreate_PreviewReleaseVram(void **preview)
{
    void *bg_ctx;
    unsigned int byte_size;
    void *vram_ptr;

    bg_ctx = preview[1];
    byte_size = OV_PTR(unsigned int *, bg_ctx)[20];
    vram_ptr = G2_GetBG3ScrPtr();
    AT1_MI_CpuFillFast(0, vram_ptr, byte_size);
    bg_ctx = preview[1];
    byte_size = OV_PTR(unsigned int *, bg_ctx)[21];
    vram_ptr = G10_GxMainBg3CharPtr();
    AT1_MI_CpuFillFast(0, vram_ptr, byte_size);
    SpriteBank_PurgeKey(G2dResMgr_GetInstance(), 1);
    SpriteBank_PurgeKey(G2dResMgr_GetInstance(), 0);
}
