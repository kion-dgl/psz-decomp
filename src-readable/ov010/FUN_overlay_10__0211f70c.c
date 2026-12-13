// FUN_overlay_10__0211f70c - readable. matched: src/ov010/FUN_overlay_10__0211f70c.c
/* Initialize sub-screen BG3, sprite sheets, text canvas, and optional prompt handler for the keyboard. */
#define OV_SELF_0211F70C
#define OV10_ARM_CALLS
#include "psz_ov010.h"

#pragma opt_propagation off
void WifiMenu_Kb_InitGraphics(char *kb)
{
    int baseSlot = 4;
    unsigned int prevPlanes, boxWidth;
    WifiMenuCanvasDesc canvasDesc;
    int sheetIdx;
    void *assetDir, *promptObj;

    prevPlanes = (OV_REG_DISPCNT_MAIN & 0x1f00) >> 8;
    OV_REG_DISPCNT_MAIN = (OV_REG_DISPCNT_MAIN & ~0x1f00) | ((prevPlanes | 8) << 8);

    *OV10_REG_SUB_BG3CNT = OV_U16((baseSlot << 2) | ((baseSlot << 8) | (0x80 | (*OV10_REG_SUB_BG3CNT & 0x43))));
    {
        char *bgLayer = kb + 172;
        void *bgAsset = g_WifiMenu_KbFallbackBlock.bgAssetName;
        G2dBgLayer_LoadSync(bgLayer, bgAsset, 7, baseSlot, baseSlot);
    }
    assetDir = g_WifiMenu_KbAssetDir;
    sheetIdx = 0;
    do {
        int byteOff, handle;
        if (OV_S32_AT(kb, 0) == 1) {
            byteOff = sheetIdx * 4;
            handle = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(),
                                         OV_VPTR_AT(g_WifiMenu_KbSpriteNamesWide, byteOff), assetDir, 2);
        } else {
            byteOff = sheetIdx * 4;
            handle = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(),
                                         OV_VPTR_AT(g_WifiMenu_KbSpriteNamesDefault, byteOff), assetDir, 2);
        }
        OV_S32_AT(OV_OFF_PTR(kb, byteOff), 236) = handle;
        sheetIdx++;
    } while (sheetIdx < 4);

    AT1_MI_CpuFillFast(0, G10_GxSubBg1ScrPtr(), 2048);
    boxWidth = OV_U32_AT(kb, 144) * 10 + 8;
    canvasDesc = g_WifiMenu_KbCanvasDesc;
    canvasDesc.words[1] = boxWidth;
    canvasDesc.words[3] = OV_U32(WifiMenu_Kb_GetTextOffsetX(kb)) + 90;
    TextCanvas_InitFromDesc(kb + 176, &canvasDesc);
    TextBoxCanvas_ClearSurface(kb + 176, 0);
    if (OV_S32_AT(kb, 0) == 3 && OV_VPTR_AT(kb, 256) == 0) {
        promptObj = psz_new(8);
        if (promptObj)
            promptObj = G8SoundSubHandler_Init(promptObj);
        OV_VPTR_AT(kb, 256) = promptObj;
    }
}
