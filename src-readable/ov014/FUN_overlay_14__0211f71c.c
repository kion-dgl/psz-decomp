// FUN_overlay_14__0211f71c - readable. matched: src/ov014/FUN_overlay_14__0211f71c.c
/* Clear keyboard text canvas, release loaded sprite handles, and zero BG0 VRAM buffers. */
#define OV_SELF_0211F71C
#define OV014_ARM_BG0_FILL
#include "psz_ov014.h"

void MainMenu_KbReleaseGraphics(MainMenuKb *kb)
{
    int slot_idx;

    TextBoxCanvas_ClearSurface(kb->text_canvas, 0);
    PaletteFade_Reset(kb->text_canvas);
    for (slot_idx = 0; slot_idx < 4; slot_idx++) {
        if (kb->sprite_handles[slot_idx] != -1)
            G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), &kb->sprite_handles[slot_idx]);
    }
    SpriteBank_PurgeKey(G2dResMgr_GetInstance(), 2);
    {
        unsigned char *bg_ctx = kb->bg_layer_ctx;
        int char_bytes = OV014_BG_CHAR_SIZE(bg_ctx);
        AT1_MI_CpuFillFast(0, G2_GetBG0CharPtr(bg_ctx), char_bytes);
    }
    {
        unsigned char *bg_ctx = kb->bg_layer_ctx;
        int scr_bytes = OV014_BG_SCR_SIZE(bg_ctx);
        AT1_MI_CpuFillFast(0, G2_GetBG0ScrPtr(bg_ctx), scr_bytes);
    }
}
