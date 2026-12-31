// FUN_overlay_11__0211fa1c - readable. matched: src/ov011/FUN_overlay_11__0211fa1c.c
/* Clear the keyboard text canvas, release all 4 sprite banks, and wipe sub BG0 VRAM. */
#define OV_SELF_0211FA1C
#define OV011_ARM_GX_BG0_ARG
#define OV011_ARM_CPU_FILL_FAST
#include "psz_ov011.h"

void CharCreate_KbReleaseGraphics(CharCreateKb *kb)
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
        int char_bytes = OV011_BG_CHAR_SIZE(bg_ctx);
        AT1_MI_CpuFillFast(0, G2_GetBG0CharPtr(bg_ctx), OV_U32(char_bytes));
    }
    {
        unsigned char *bg_ctx = kb->bg_layer_ctx;
        int scr_bytes = OV011_BG_SCR_SIZE(bg_ctx);
        AT1_MI_CpuFillFast(0, G2_GetBG0ScrPtr(bg_ctx), OV_U32(scr_bytes));
    }
}
