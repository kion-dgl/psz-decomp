// FUN_overlay_15__0212650c - readable. matched: src/ov015/FUN_overlay_15__0212650c.c
/* Set pressed or released visual state for an alpha keyboard key. */
#define OV_SELF_0212650C
#include "psz_ov015_a.h"

void WifiPlayA_AlphaKbdSetKeyState(int index, int state) {
    unsigned int *entry;
    if (index < 0) return;
    if (index < 47) {
        entry = *OV_PTR(unsigned int **, (g_WifiPlayA_AlphaKbdState + 48 + index * 4));
        *entry = 0xfffff3ffu & *entry;
        (OV_PTR(unsigned short *, entry))[2] = ((OV_PTR(unsigned short *, entry))[2] & ~0xf000) | (g_WifiPlayA_AlphaKbdKeyPalNormal[state] << 12);
        return;
    }
    if (index - 47 < 4) {
        entry = *OV_PTR(unsigned int **, (g_WifiPlayA_AlphaKbdState + 236 + (index - 47) * 4));
        *entry = 0xfffff3ffu & *entry;
        (OV_PTR(unsigned short *, entry))[2] = ((OV_PTR(unsigned short *, entry))[2] & ~0xf000) | (g_WifiPlayA_AlphaKbdKeyPalNormal[state] << 12);
        return;
    }
    WifiPlayB_SpriteSetPriority(*OV_PTR(void **, (g_WifiPlayA_AlphaKbdState + 252 + (index - 51) * 4)), -1, 0, g_WifiPlayA_AlphaKbdKeyPalPressed[state]);
}
