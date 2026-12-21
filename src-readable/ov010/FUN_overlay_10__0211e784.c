// FUN_overlay_10__0211e784 - readable. matched: src/ov010/FUN_overlay_10__0211e784.c
/* Copy one page's key-grid pointer and 4 character-map variant pointers into a page slot. */
#define OV_SELF_0211E784
#include "psz_ov010.h"

void WifiMenu_KbTables_CopyPage(unsigned int *tables, unsigned int *slotOut, int pageIdx)
{
    if (pageIdx >= 0 && pageIdx < 6) {
        int variantIdx;
        slotOut[0] = tables[pageIdx];
        for (variantIdx = 0; variantIdx < 4; variantIdx++) {
            unsigned int mapPtr = OV_U32_AT(OV_OFF_PTR(OV_OFF_PTR(tables, pageIdx * 16), variantIdx * 4), 24);
            if (variantIdx >= 0 && variantIdx < 4)
                slotOut[variantIdx + 1] = mapPtr;
        }
    }
}
