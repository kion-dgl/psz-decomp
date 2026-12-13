// FUN_overlay_7__0211efb8 - readable. matched: src/ov007/FUN_overlay_7__0211efb8.c
/* Populate a two-word output buffer with the entry kind and secondary flags for an entry index. */
#define OV_SELF_0211EFB8
#include "psz_ov007.h"

void ResultScreen_ListWidgetGetEntryPair(void *widget, unsigned int *pair_out, int entry_idx)
{
    pair_out[0] = ResultScreen_GetEntryKind(entry_idx);
    pair_out[1] = ResultScreen_GetEntryFlags(entry_idx);
}
