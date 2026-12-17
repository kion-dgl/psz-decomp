// FUN_overlay_18__02121f3c - readable. matched: src/ov018/FUN_overlay_18__02121f3c.c
/* Configure BG registers, load all 4 keyboard sprite sheets, and initialize the input text box. */
#define OV_SELF_02121F3C
#define OV018_ARM_SUBBG1_FILL
#include "psz_ov018.h"

#pragma opt_propagation off

void WirelessMenu_KbInitGraphics(char *kb)
{
    unsigned int plane_bits, box_width;
    int char_base, scr_base, bank_idx;
    void *shared_asset;
    WirelessMenuTextCanvasDescU canvas_cfg;
    char_base = 4;
    scr_base = 4;
    plane_bits = (OV018_REG_DISPCNT_MAIN & 0x1f00) >> 8;
    OV018_REG_DISPCNT_MAIN = (OV018_REG_DISPCNT_MAIN & 0xffffe0ff) | ((plane_bits | 8) << 8);
    OV018_REG_BG3CNT_SUB = OV_U16((scr_base << 2) | ((char_base << 8) | (0x80 | (OV018_REG_BG3CNT_SUB & 0x43))));
    {
        void *bg_layer = kb + 172;
        void *bg_path = g_WirelessMenu_KbFallbackHeader.bg_path;
        G2dBgLayer_LoadSync(bg_layer, bg_path, 7, 4, 4);
    }
    shared_asset = g_WirelessMenu_KbSharedAsset[0];
    bank_idx = 0;
    do {
        int byte_off;
        int sprite_handle;
        if (OV_U32_AT(kb, 0) == 1) {
            byte_off = bank_idx << 2;
            sprite_handle = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(),
                                                OV_VPTR_AT(g_WirelessMenu_KbSpritePathsAlt, byte_off),
                                                shared_asset, 2);
        } else {
            byte_off = bank_idx << 2;
            sprite_handle = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(),
                                                OV_VPTR_AT(g_WirelessMenu_KbSpritePathsMain, byte_off),
                                                shared_asset, 2);
        }
        OV_S32_AT(OV_OFF_PTR(kb, byte_off), 236) = sprite_handle;
        bank_idx++;
    } while (bank_idx < 4);
    AT1_MI_CpuFillFast(0, G10_GxSubBg1ScrPtr(), 0x800);
    box_width = OV_U32_AT(kb, 144) * 10 + 8;
    canvas_cfg = g_WirelessMenu_KbTextCanvasDesc;
    canvas_cfg.words[1] = box_width;
    canvas_cfg.words[3] = WirelessMenu_KbGetTextXOffset(kb) + 90;
    TextCanvas_InitFromDesc(kb + 176, &canvas_cfg);
    TextBoxCanvas_ClearSurface(kb + 176, 0);
    if (OV_U32_AT(kb, 0) == 3 && !OV_VPTR_AT(kb, 256)) {
        void *prompt_obj = psz_new(8);
        if (prompt_obj)
            prompt_obj = G8SoundSubHandler_Init(prompt_obj);
        OV_VPTR_AT(kb, 256) = prompt_obj;
    }
}
