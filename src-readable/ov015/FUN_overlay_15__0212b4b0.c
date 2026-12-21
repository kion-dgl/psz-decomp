// FUN_overlay_15__0212b4b0 - readable. matched: src/ov015/FUN_overlay_15__0212b4b0.c
/* Position the AP list row and icon OAM sprites for the current scroll. */
#define OV_SELF_0212B4B0
#define OV015A_V_G_WIFIPLAYA_APLISTSTATE_3
#include "psz_ov015_a.h"

void WifiPlayA_ApListUpdateScrollOam(void) {
    int y = 54 - FX_ModS32(g_WifiPlayA_ApListState.b, 28);
    int count = g_WifiPlayA_ApListState.state[81];
    int i;
    if (count > 5) count = 5;
    for (i = 0; i < count; i++) {
        unsigned int *entry = *OV_PTR(unsigned int **, (g_WifiPlayA_ApListState.state + 16 + i * 4));
        *entry = (*entry & 0xfe00ff00u) | (unsigned char)(y - 2) | 0x00b30000;
        entry = *OV_PTR(unsigned int **, (g_WifiPlayA_ApListState.state + 36 + i * 4));
        *entry = (*entry & 0xfe00ff00u) | (unsigned char)(y + 1) | 0x00d20000;
        y += 28;
    }
    g_WifiPlayA_ApListState.state[86] = 1;
}
