// FUN_overlay_14__02120180 - readable. matched: src/ov014/FUN_overlay_14__02120180.c
/* Reset BG1CNT, zero BG3 screen/char VRAM regions, and purge sprite bank keys 1 and 0. */
#define OV_SELF_02120180
#include "psz_ov014.h"

void MainMenu_PreviewReleaseVram(MainMenuPreview *preview)
{
    int clear_size;
    void *vram_ptr;

    MainMenu_SetMainBg1Control(0, 1, 0, 1, 0);
    clear_size = OV_S32_AT(preview->bg_layer_ctx, 0x50);
    vram_ptr = G2_GetBG3ScrPtr();
    AT1_MI_CpuFillFast(0, vram_ptr, OV_U32(clear_size));
    clear_size = OV_S32_AT(preview->bg_layer_ctx, 0x54);
    vram_ptr = G10_GxMainBg3CharPtr();
    AT1_MI_CpuFillFast(0, vram_ptr, OV_U32(clear_size));
    SpriteBank_PurgeKey(G2dResMgr_GetInstance(), 1);
    SpriteBank_PurgeKey(G2dResMgr_GetInstance(), 0);
}
