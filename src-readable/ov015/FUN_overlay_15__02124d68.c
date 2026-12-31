// FUN_overlay_15__02124d68 - readable. matched: src/ov015/FUN_overlay_15__02124d68.c
/* Advance the busy-indicator palette animation frame. */
#define OV_SELF_02124D68
#define OV015A_V_G_WIFIPLAYA_BUSYICONANIMTABLE_1
#define OV015A_V_G_WIFIPLAYA_BUSYICONSTATE_2
#include "psz_ov015_a.h"

void WifiPlayA_BusyIconTick(void) {
    unsigned char *state;
    unsigned int *entry;
    unsigned int palette;
    int tick = FX_ModS32(g_WifiPlayA_BusyIconState[9] + 1, 40);
    g_WifiPlayA_BusyIconState[9] = tick;
    tick = FX_DivS32(g_WifiPlayA_BusyIconState[9], 5) + 71;
    WifiPlayB_SpriteApplyCell(0, tick, OV_VPTR_AT(g_WifiPlayA_BusyIconState, 4));
    entry = OV015A_U32P_AT(g_WifiPlayA_BusyIconState, 4);
    (OV_PTR(unsigned short *, entry))[2] = ((OV_PTR(unsigned short *, entry))[2] & ~0xc00u) | 0x400;
    state = g_WifiPlayA_BusyIconState;
    palette = g_WifiPlayA_BusyIconAnimTable[state[8]];
    entry = OV015A_U32P_AT(state, 4);
    *entry &= ~0xc00u;
    (OV_PTR(unsigned short *, entry))[2] = ((OV_PTR(unsigned short *, entry))[2] & ~0xf000u) | (palette << 12);
    entry = OV015A_U32P_AT(g_WifiPlayA_BusyIconState, 4);
    *entry = (*entry & 0xfe00ff00u) | 0x00e6008b;
}
