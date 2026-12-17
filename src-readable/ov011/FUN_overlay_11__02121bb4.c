// FUN_overlay_11__02121bb4 - readable. matched: src/ov011/FUN_overlay_11__02121bb4.c
/* Clear sub BG1 screen VRAM and initialize the customization text canvas at the given rectangle. */
#define OV_SELF_02121BB4
#include "psz_ov011.h"

void CharCreate_CustomizeSetupTextCanvas(CharCreateCustomizePanel *panel, int pos_x, int pos_y,
                                         int width, int height)
{
    CharCreateCanvasDesc canvas_cfg;

    AT1_MI_CpuFillFast(0, G10_GxSubBg1ScrPtr(), 2048);
    canvas_cfg = g_CharCreate_CustomizeCanvasDesc;
    canvas_cfg.words[1] = OV_U32(pos_x);
    canvas_cfg.words[2] = OV_U32(pos_y);
    canvas_cfg.words[3] = OV_U32(width);
    canvas_cfg.words[4] = OV_U32(height);
    TextCanvas_InitFromDesc(panel->text_canvas, &canvas_cfg);
    TextBoxCanvas_ClearSurface(panel->text_canvas, 0);
}
