// FUN_overlay_11__0211e988 - readable. matched: src/ov011/FUN_overlay_11__0211e988.c
/* Construct a keyboard page entry with null grid, zeroed table slots, and variant index 0. */
#define OV_SELF_0211E988
#include "psz_ov011.h"

void *CharCreate_KbPageEntryCtor(CharCreateKbPageEntry *entry)
{
    int slot_idx;
    entry->grid = 0;
    FbMem_ZeroBytes(entry->char_tables, 16);
    entry->variant_idx = 0;
    for (slot_idx = 0; slot_idx < 4; slot_idx++)
        entry->char_tables[slot_idx] = 0;
    return entry;
}
