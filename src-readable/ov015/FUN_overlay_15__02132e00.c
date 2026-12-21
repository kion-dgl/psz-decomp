// FUN_overlay_15__02132e00 - readable. matched: src/ov015/FUN_overlay_15__02132e00.c
/* Create modal popup dialog frame, button sprites, text canvas, and open task. */
#define OV_SELF_02132E00
#include "psz_ov015_b.h"

void WifiPlayB_OpenPopupDialog(int a0, int mode, int a2, int a3, int a4) {
    WifiPlayB_02132E00_LocalCfg cfg;
    int r_val;
    int i;
    cfg.b[0] = g_WifiPlayB_PopupWinEffectFlags.b[0];
    cfg.b[1] = g_WifiPlayB_PopupWinEffectFlags.b[1];
    cfg.b[2] = g_WifiPlayB_PopupWinEffectFlags.b[2];
    cfg.b[3] = g_WifiPlayB_PopupWinEffectFlags.b[3];
    cfg.b[4] = g_WifiPlayB_PopupWinEffectFlags.b[4];
    cfg.b[5] = g_WifiPlayB_PopupWinEffectFlags.b[5];

    r_val = WifiPlayB_FormatDialogText(g_WifiPlayB_DialogTextPool, a0, a3, a4);
    g_WifiPlayB_DialogCtx = OV_U8PTR(WifiPlayB_HeapCalloc(0x20, 4));
    g_WifiPlayB_DialogCtx[0x1c] = OV_U8(mode);
    (OV_S8PTR(g_WifiPlayB_DialogCtx))[0x1b] = -2;
    g_WifiPlayB_DialogCtx[0x1e] = OV_U8(a2);

    G2x_ChangeBlendBrightness(OV015B_MAIN_BLDCNT_VPTR, 0x1f, 0);
    *OV015B_VPPTR((g_WifiPlayB_DialogCtx + 0)) = WifiPlayB_CreateCellSprite(0, g_WifiPlayB_PopupFrameCellIds[mode], 0);
    WifiPlayB_SetSpritePos(*OV015B_VPPTR((g_WifiPlayB_DialogCtx + 0)), -1, 0x100, 0);
    WifiPlayB_SetSpritePriority(*OV015B_VPPTR((g_WifiPlayB_DialogCtx + 0)), -1, 0);

    for (i = 0; i < g_WifiPlayB_PopupBtnCounts[mode]; i++) {
        *OV015B_VPPTR((g_WifiPlayB_DialogCtx + 8 + i * 4)) = WifiPlayB_CreateCellSprite(0, g_WifiPlayB_PopupBtnCellIds[mode * 2 + i], 0);
        WifiPlayB_SetSpritePos(*OV015B_VPPTR((g_WifiPlayB_DialogCtx + 8 + i * 4)), -1, 0x100, 0);
        WifiPlayB_SetSpritePriority(*OV015B_VPPTR((g_WifiPlayB_DialogCtx + 8 + i * 4)), -1, 0);
    }

    *OV015B_VPPTR((g_WifiPlayB_DialogCtx + 16)) = WifiPlayB_CreateObjTextCanvas(0, 0x20, 0xc, 1, &cfg, 0);
    *OV015B_VPPTR((g_WifiPlayB_DialogCtx + 4)) = WifiPlayB_AllocOamSprite(0, cfg.obj_count, 0);
    WifiPlayB_DrawAlignedCanvasText(
        *OV015B_VPPTR((g_WifiPlayB_DialogCtx + 16)),
        0,
        0,
        g_WifiPlayB_PopupTextBounds[mode].w0,
        g_WifiPlayB_PopupTextBounds[mode].w2,
        2,
        WifiPlayB_GetMessageTable(),
        r_val);
    WifiPlayB_AttachCanvasToSprite(*OV015B_VPPTR((g_WifiPlayB_DialogCtx + 16)), 0x100, 0, *OV015B_VPPTR((g_WifiPlayB_DialogCtx + 4)), 0);
    WifiPlayB_SetGxWindowMask(0, 0, 0x1f, 0);
    WifiPlayB_SetGxWindowMask(0, 1, 0x1f, cfg.b[g_WifiPlayB_DialogCtx[0x1c]]);
    WifiPlayB_SetGxWindowMask(0, 3, 0x1f, 1);
    WifiPlayB_SetGxWindowRect(0, 1, g_WifiPlayB_PopupOuterWinRect);
    WifiPlayB_LayoutPopupAtY(0xc0);
    OV_REG_DISPCNT_MAIN = (OV_REG_DISPCNT_MAIN & 0xffff1fffu) | 0x6000u;
    if (a2)
        *OV015B_VPPTR((g_WifiPlayB_DialogCtx + 20)) = WifiPlayB_SpawnTask(1, WifiPlayB_PopupDimInTask, 0, 0x78);
    else
        *OV015B_VPPTR((g_WifiPlayB_DialogCtx + 20)) = WifiPlayB_SpawnTask(1, WifiPlayB_PopupSlideUpTask, 0, 0x78);
}
