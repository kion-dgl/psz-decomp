// FUN_overlay_15__0212db94 - readable. matched: src/ov015/FUN_overlay_15__0212db94.c
/* Position all row, arrow, and cursor OAM sprites for the scroll offset. */
#define OV_SELF_0212DB94
#define OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_11
#include "psz_ov015_a.h"

static inline void G2_GetOBJPosition(const WifiPlayA_GXOamAttr_0212DB94 *oam, unsigned int *x, unsigned int *y) {
    *x = (oam->a & 0x01ff0000u) >> 16;
    *y = oam->a & 0x000000ffu;
}

static inline void G2_SetOBJPosition(WifiPlayA_GXOamAttr_0212DB94 *oam, int x, int y) {
    oam->a = (oam->a & 0xfe00ff00u) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void WifiPlayA_ManualSettingsUpdateScrollOam(void) {
    int q, y, objX, objY, i, curY;
    q = FX_DivS32(g_WifiPlayA_ManualSettingsState.scroll, 29);
    y = 52 - FX_ModS32(g_WifiPlayA_ManualSettingsState.scroll, 29);

    if (g_WifiPlayA_ManualSettingsState.mgr->cursor) {
        if (q == 0)
            objX = 38; else
                objX = 256;
        G2_SetOBJPosition(g_WifiPlayA_ManualSettingsState.mgr->cursor, objX, y);
    }

    curY = y;
    for (i = 0; i < 5; i++) {
        G2_GetOBJPosition(g_WifiPlayA_ManualSettingsState.mgr->rows[i], OV_PTR(unsigned int *, &objX), OV_PTR(unsigned int *, &objY));
        G2_SetOBJPosition(g_WifiPlayA_ManualSettingsState.mgr->rows[i], objX, curY);
        curY += 29;
    }

    if (q <= 2) {
        G2_GetOBJPosition(g_WifiPlayA_ManualSettingsState.mgr->top, OV_PTR(unsigned int *, &objX), OV_PTR(unsigned int *, &objY));
        G2_SetOBJPosition(g_WifiPlayA_ManualSettingsState.mgr->top, objX, y + (2 - q) * 29);
    } else
        G2_SetOBJPosition(g_WifiPlayA_ManualSettingsState.mgr->top, 256, 0);

    if (q >= 2 && q <= 6) {
        G2_GetOBJPosition(g_WifiPlayA_ManualSettingsState.mgr->bottom, OV_PTR(unsigned int *, &objX), OV_PTR(unsigned int *, &objY));
        G2_SetOBJPosition(g_WifiPlayA_ManualSettingsState.mgr->bottom, objX, y + (6 - q) * 29);
    } else
        G2_SetOBJPosition(g_WifiPlayA_ManualSettingsState.mgr->bottom, 256, 0);

    g_WifiPlayA_ManualSettingsState.mgr->dirty = 1;
}
