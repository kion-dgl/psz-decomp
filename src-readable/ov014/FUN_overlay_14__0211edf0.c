// FUN_overlay_14__0211edf0 - readable. matched: src/ov014/FUN_overlay_14__0211edf0.c
/* Return the selected character table for the active page or lazily init the fallback table. */
#define OV_SELF_0211EDF0
#define OV014_ARM_ATEXIT
#include "psz_ov014.h"

void *MainMenu_KbGetActiveCharTable(MainMenuKb *kb, int variant_override)
{
    void *table_ptr = 0;
    if (kb->active_zone == 0 && kb->active_page >= 0 && kb->active_page < 2) {
        MainMenuKbPageEntry *entry = &kb->page_entries[kb->active_page];
        if (variant_override >= 0 && variant_override < 4)
            table_ptr = entry->char_tables[variant_override];
        else if (entry->variant_idx >= 0 && entry->variant_idx < 4)
            table_ptr = entry->char_tables[entry->variant_idx];
        else
            table_ptr = 0;
    }
    if (table_ptr)
        return table_ptr;
    if (!(g_MainMenu_KbGlobals.char_table_fallback_guard & 1u)) {
        MainMenu_KbCharTableCtor(g_MainMenu_KbFallbackCharTbl, 0, 0);
        crt_register_atexit(g_MainMenu_KbFallbackCharTbl, MainMenu_KbCharTableDtor, g_MainMenu_KbCharTblAtExitNode);
        g_MainMenu_KbGlobals.char_table_fallback_guard |= 1u;
    }
    return g_MainMenu_KbFallbackCharTbl;
}
