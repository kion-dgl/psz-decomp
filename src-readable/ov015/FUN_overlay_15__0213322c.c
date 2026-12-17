// FUN_overlay_15__0213322c - readable. matched: src/ov015/FUN_overlay_15__0213322c.c
/* Position popup frame, text, buttons, and clip window for vertical offset y. */
#define OV_SELF_0213322C
#include "psz_ov015_b.h"

void WifiPlayB_LayoutPopupAtY(int y) {
    unsigned char *state;
    int mode, i, top, bottom;
    unsigned short rect[4];
    state = g_WifiPlayB_DialogCtx;
    WifiPlayB_SetSpritePos(*OV015B_VPPTR(state), -1, g_WifiPlayB_PopupFrameOrigin[state[28]][0], y);
    state = g_WifiPlayB_DialogCtx;
    WifiPlayB_SetSpritePos(*OV015B_VPPTR((state + 4)), -1, g_WifiPlayB_PopupFrameOrigin[state[28]][0] + 8, y + 8);
    state = g_WifiPlayB_DialogCtx;
    WifiPlayB_ClipPopupSpriteY(*OV015B_VPPTR(state), y);
    state = g_WifiPlayB_DialogCtx;
    WifiPlayB_ClipPopupSpriteY(*OV015B_VPPTR((state + 4)), y);
    state = g_WifiPlayB_DialogCtx;
    mode = state[28];
    for (i = 0; i < g_WifiPlayB_PopupBtnCounts[mode]; i++) {
        int entry = g_WifiPlayB_PopupBtnPosIdx[mode][i];
        state = g_WifiPlayB_DialogCtx;
        {
        const unsigned short *position = g_WifiPlayB_PopupBtnCoords[mode][entry];
        WifiPlayB_SetSpritePos(*OV015B_VPPTR((state + 8 + 4 * i)), -1, position[0], y + position[1] - g_WifiPlayB_PopupFrameOrigin[mode][1]);
        }
        state = g_WifiPlayB_DialogCtx;
        WifiPlayB_ClipPopupSpriteY(*OV015B_VPPTR((state + 8 + 4 * i)), y);
        state = g_WifiPlayB_DialogCtx;
        mode = state[28];
    }
    top = OV_U8(y);
    if (top >= 192) {
        bottom = 0;
        top = 0;
    } else
        bottom = top + g_WifiPlayB_PopupFrameHeight[mode][0];
    if (bottom > 192) bottom = 192;
    WifiPlayB_PackRect16(g_WifiPlayB_PopupFrameOrigin[mode][0], top, g_WifiPlayB_PopupFrameOrigin[mode][0] + g_WifiPlayB_PopupFrameWidth[mode][0], bottom, rect);
    WifiPlayB_SetGxWindowRect(0, 0, rect);
}
