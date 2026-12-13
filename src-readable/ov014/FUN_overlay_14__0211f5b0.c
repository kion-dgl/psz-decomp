// FUN_overlay_14__0211f5b0 - readable. matched: src/ov014/FUN_overlay_14__0211f5b0.c
/* Configure keyboard BG/display registers, load sprite handles, and initialize the text canvas. */
#define OV_SELF_0211F5B0
#define OV014_ARM_SUBBG1_FILL
#include "psz_ov014.h"

#pragma opt_propagation off

void MainMenu_KbInitGraphics(MainMenuKb *kb)
{
    unsigned int prev_planes;
    MainMenuCanvasDesc canvas_desc;
    int tile_base = 4;
    unsigned int text_width;
    int slot_idx;
    void *palette_dir;

    prev_planes = (OV_REG_DISPCNT_MAIN & 0x1f00u) >> 8;
    OV_REG_DISPCNT_MAIN = (OV_REG_DISPCNT_MAIN & ~0x1f00u) | ((prev_planes | 8u) << 8);
    *OV014_REG_BG3CNT_SUB = OV_U16((tile_base << 2) | ((tile_base << 8) | (0x80 | (*OV014_REG_BG3CNT_SUB & 0x43))));
    {
        void *bg_slot = &kb->bg_layer_ctx;
        void *bg_path = g_MainMenu_KbBgPath;
        G2dBgLayer_LoadSync(bg_slot, bg_path, 7, tile_base, tile_base);
    }
    palette_dir = g_MainMenu_KbAssetPaths[3];
    slot_idx = 0;
    do {
        int handle;
        if (kb->input_mode == 1u)
            handle = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(), g_MainMenu_KbSpritePathsAlt[slot_idx], palette_dir, 2);
        else
            handle = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(), g_MainMenu_KbSpritePathsMain[slot_idx], palette_dir, 2);
        kb->sprite_handles[slot_idx] = handle;
        slot_idx++;
    } while (slot_idx < 4);

    AT1_MI_CpuFillFast(0, G10_GxSubBg1ScrPtr(), 2048);
    text_width = OV_U32(kb->max_len) * 10u + 8u;
    canvas_desc = g_MainMenu_KbTextCanvasDesc;
    canvas_desc.words[1] = text_width;
    canvas_desc.words[3] = OV_U32(MainMenu_KbGetTextXOffset(kb)) + 90u;
    TextCanvas_InitFromDesc(kb->text_canvas, &canvas_desc);
    TextBoxCanvas_ClearSurface(kb->text_canvas, 0);

    if (kb->input_mode == 3u && kb->prompt_sprite == 0) {
        void *sprite_obj = psz_new(8);
        if (sprite_obj)
            sprite_obj = G8SoundSubHandler_Init(sprite_obj);
        kb->prompt_sprite = sprite_obj;
    }
}
