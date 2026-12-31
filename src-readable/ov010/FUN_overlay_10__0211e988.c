// FUN_overlay_10__0211e988 - readable. matched: src/ov010/FUN_overlay_10__0211e988.c
/* Construct a keyboard page slot, clearing its key grid, 4 variant pointers, and active index. */
#define OV_SELF_0211E988
#include "psz_ov010.h"

WifiMenuKbPageSlot *WifiMenu_KbPageSlot_Ctor(WifiMenuKbPageSlot *slot)
{
    int variantIdx;

    slot->keyGrid = 0;
    FbMem_ZeroBytes(slot->charMaps, 16);
    slot->activeVariant = 0;
    for (variantIdx = 0; variantIdx < 4; variantIdx++)
        slot->charMaps[variantIdx] = 0;
    return slot;
}
