// FUN_overlay_15__021275e8 - readable. matched: src/ov015/FUN_overlay_15__021275e8.c
/* Set pressed or released visual state for a numeric keyboard key. */
#define OV_SELF_021275E8
#define OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_1
#include "psz_ov015_a.h"

void WifiPlayA_NumKbdSetKeyState(int index, int state) {
    unsigned int *entry;
    if (index < 0) return;
    if (index < 10) {
        entry = *OV_PTR(unsigned int **, (g_WifiPlayA_NumKbdState + 16 + index * 4));
        *entry = 0xfffff3ffu & *entry;
        (OV_PTR(unsigned short *, entry))[2] = ((OV_PTR(unsigned short *, entry))[2] & ~0xf000) | (g_WifiPlayA_NumKbdKeyPalPressed[state] << 12);
        return;
    }
    if (index - 10 < 2) {
        entry = *OV_PTR(unsigned int **, (g_WifiPlayA_NumKbdState + 56 + (index - 10) * 4));
        *entry = 0xfffff3ffu & *entry;
        (OV_PTR(unsigned short *, entry))[2] = ((OV_PTR(unsigned short *, entry))[2] & ~0xf000) | (g_WifiPlayA_NumKbdKeyPalPressed[state] << 12);
        return;
    }
    WifiPlayB_SpriteSetPriority(*OV_PTR(void **, (g_WifiPlayA_NumKbdState + 64 + (index - 12) * 4)), -1, 0, g_WifiPlayA_NumKbdKeyPalNormal[state]);
}
