// FUN_overlay_14__0211e68c - readable. matched: src/ov014/FUN_overlay_14__0211e68c.c
/* Construct a keyboard page entry with null grid, zeroed table slots, and variant 0. */
#define OV_SELF_0211E68C
#include "psz_ov014.h"

void *MainMenu_KbPageEntryCtor(MainMenuKbPageEntry *entry)
{
    int slot_idx;
    entry->grid = 0;
    FbMem_ZeroBytes(entry->char_tables, 16);
    entry->variant_idx = 0;
    for (slot_idx = 0; slot_idx < 4; slot_idx++)
        entry->char_tables[slot_idx] = 0;
    return entry;
}
