// FUN_overlay_7__0211f11c - readable. matched: src/ov007/FUN_overlay_7__0211f11c.c
/* Construct the sub-screen detail panel, configure sub BG3, load background, and init text canvases. */
#define OV_SELF_0211F11C
#define OV007_ARM_HELPERS
#include "psz_ov007.h"

void *ResultScreen_DetailPanelCtor(char *panel)
{
    ResultScreenTextDesc name_desc, code_desc;
    int tile_cursor, tile_cols;

    OV_VPTR_AT(panel, 0) = g_ResultScreen_DetailVtable;
    G2dBgLayer_Ctor(panel + 4);
    PaletteFade_Ctor(panel + 8);
    PaletteFade_Ctor(panel + 68);
    G8SoundSubHandler_Init(panel + 128);
    G2_SetVisiblePlaneMask(8);
    ResultScreen_SetSubBg3Control(0, 1, 4, 4);
    G2dBgLayer_LoadSync(panel + 4, g_ResultScreen_DetailBgPath, 7, 4, 4);
    AT1_MI_CpuFillFast(0, G10_GxSubBg1ScrPtr(), 2048);
    tile_cursor = 1;
    name_desc = g_ResultScreen_NameTextDesc;
    name_desc.words[0] = 1;
    TextCanvas_InitFromDesc(panel + 8, &name_desc);
    TextBoxCanvas_ClearSurface(panel + 8, 0);
    tile_cols = TextBox_CalcTileSpan(panel + 8, 200, 28);
    tile_cursor += tile_cols * TextBox_CalcTileSpan(panel + 8, 10, 48);
    code_desc = g_ResultScreen_CodeTextDesc;
    code_desc.words[0] = tile_cursor;
    TextCanvas_InitFromDesc(panel + 68, &code_desc);
    TextBoxCanvas_ClearSurface(panel + 68, 0);
    return panel;
}
