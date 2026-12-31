// FUN_overlay_11__0211f8b0 - readable. matched: src/ov011/FUN_overlay_11__0211f8b0.c
/* Initialize sub-screen BG3, sprite banks, text canvas, and optional prompt sprite for the soft keyboard. */
#define OV_SELF_0211F8B0
#define OV011_ARM_GX_SUB_BG1
#define OV011_ARM_CPU_FILL_FAST
#include "psz_ov011.h"

#pragma opt_propagation off
void CharCreate_KbInitGraphics(CharCreateKb *kb)
{
    unsigned int bg_slot = 4;
    unsigned int disp_layers = (*OV011_REG_DISPCNT_MAIN & 0x1f00u) >> 8;
    *OV011_REG_DISPCNT_MAIN = (*OV011_REG_DISPCNT_MAIN & 0xffffe0ffu) | ((disp_layers | 8u) << 8);
    *OV011_REG_BG3CNT_SUB = OV_U16((bg_slot << 2) | ((bg_slot << 8) | (0x80u | (*OV011_REG_BG3CNT_SUB & 0x43u))));
    {
        unsigned char **bg_dst = &kb->bg_layer_ctx;
        void *bg_res = g_CharCreate_KbBgPath;
        G2dBgLayer_LoadSync(bg_dst, bg_res, 7, bg_slot, bg_slot);
    }
    {
        void *dir_path = g_CharCreate_KbDirPath;
        int bank_idx = 0;
        do {
            int byte_off;
            int sprite_id;
            if (kb->input_mode == 1u) {
                byte_off = bank_idx << 2;
                sprite_id = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(),
                                                OV_VPTR_AT(g_CharCreate_KbSpritePathsAlt, byte_off),
                                                dir_path, 2);
            } else {
                byte_off = bank_idx << 2;
                sprite_id = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(),
                                                OV_VPTR_AT(g_CharCreate_KbSpritePathsMain, byte_off),
                                                dir_path, 2);
            }
            OV_S32_AT(OV_CPTR(kb) + byte_off, 236) = sprite_id;
            bank_idx++;
        } while (bank_idx < 4);
    }
    AT1_MI_CpuFillFast(0, G10_GxSubBg1ScrPtr(), 0x800u);
    {
        CharCreateCanvasDesc canvas_cfg;
        unsigned int canvas_width = OV_U32(kb->max_len) * 10u + 8u;
        canvas_cfg = g_CharCreate_KbTextCanvasDesc;
        canvas_cfg.words[1] = canvas_width;
        canvas_cfg.words[3] = OV_U32(CharCreate_KbGetTextXOffset(kb)) + 90u;
        TextCanvas_InitFromDesc(kb->text_canvas, &canvas_cfg);
        TextBoxCanvas_ClearSurface(kb->text_canvas, 0);
    }
    if (kb->input_mode == 3u && !kb->prompt_sprite) {
        void *prompt_obj = psz_new(8);
        if (prompt_obj)
            prompt_obj = G8SoundSubHandler_Init(prompt_obj);
        kb->prompt_sprite = prompt_obj;
    }
}
