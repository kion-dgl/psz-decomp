// FUN_overlay_10__0211ef48 - readable. matched: src/ov010/FUN_overlay_10__0211ef48.c
/* Return the active character map for the current keyboard page, or a lazy static fallback. */
#define OV_SELF_0211EF48
#define OV10_ARM_CALLS
#include "psz_ov010.h"

typedef struct KbPageArea {
    unsigned int        padHead[3];
    WifiMenuKbPageSlot  pages[2];
    unsigned char       padMid[0x58];
    int                 zoneMode;
    int                 pageIdx;
} KbPageArea;

void *WifiMenu_Kb_GetActiveCharMap(KbPageArea *kb, int variantIdx)
{
    void *foundMap = 0;

    if (kb->zoneMode == 0) {
        int pageIdx = kb->pageIdx;
        if (pageIdx >= 0 && pageIdx < 2) {
            WifiMenuKbPageSlot *slot = &kb->pages[pageIdx];
            if (variantIdx >= 0 && variantIdx < 4)
                foundMap = slot->charMaps[variantIdx];
            else {
                int curVariant = slot->activeVariant;
                foundMap = (curVariant >= 0 && curVariant < 4) ? slot->charMaps[curVariant] : 0;
            }
        }
    }
    if (foundMap)
        return foundMap;
    if ((g_WifiMenu_KbGlobals.charMapGuard & 1) == 0) {
        g_WifiMenu_KbFallbackBlock.fallbackChars = 0;
        g_WifiMenu_KbFallbackBlock.fallbackCount = 0;
        crt_register_atexit(g_WifiMenu_KbFallbackCharMap, WifiMenu_KbCharMap_Dtor,
                            g_WifiMenu_KbCharMapAtExitNode);
        g_WifiMenu_KbGlobals.charMapGuard |= 1;
    }
    return g_WifiMenu_KbFallbackCharMap;
}
