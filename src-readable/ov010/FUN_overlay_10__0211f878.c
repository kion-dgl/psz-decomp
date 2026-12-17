// FUN_overlay_10__0211f878 - readable. matched: src/ov010/FUN_overlay_10__0211f878.c
/* Release the software keyboard's text canvas, sprite handles, and BG0 VRAM buffers. */
#define OV_SELF_0211F878
#define OV10_ARM_CALLS
#define OV10_BG0_WITH_ARG
#include "psz_ov010.h"

typedef struct KbGfxState {
    unsigned char       padHead[0xac];
    WifiMenuBgLayerRes *bgLayerRes;
    unsigned char       textCanvas[0x3c];
    int                 spriteHandles[4];
} KbGfxState;

void WifiMenu_Kb_ReleaseGraphics(KbGfxState *kb)
{
    int sheetIdx;

    TextBoxCanvas_ClearSurface(kb->textCanvas, 0);
    PaletteFade_Reset(kb->textCanvas);
    for (sheetIdx = 0; sheetIdx < 4; sheetIdx++) {
        if (kb->spriteHandles[sheetIdx] != -1)
            G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), &kb->spriteHandles[sheetIdx]);
    }
    SpriteBank_PurgeKey(G2dResMgr_GetInstance(), 2);
    {
        WifiMenuBgLayerRes *layerRes = kb->bgLayerRes;
        int charBytes = layerRes->charSize;
        AT1_MI_CpuFillFast(0, G2_GetBG0CharPtr(layerRes), charBytes);
    }
    {
        WifiMenuBgLayerRes *layerRes = kb->bgLayerRes;
        int scrBytes = layerRes->screenSize;
        AT1_MI_CpuFillFast(0, G2_GetBG0ScrPtr(layerRes), scrBytes);
    }
}
