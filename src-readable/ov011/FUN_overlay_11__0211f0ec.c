// FUN_overlay_11__0211f0ec - readable. matched: src/ov011/FUN_overlay_11__0211f0ec.c
/* Return the active keyboard glyph table (or a lazily initialized empty fallback table). */
#define OV_SELF_0211F0EC
#define OV011_USE_OV10_KB_SYMS
#define OV011_ARM_ATEXIT
#define OV011_KB_BG_AS_WORDS
#include "psz_ov011.h"

void *CharCreate_KbGetActiveCharTable(CharCreateKb *kb, int variant_override)
{
    void *found_table = 0;
    if (kb->active_zone == 0) {
        int page_idx = kb->active_page;
        if (page_idx >= 0 && page_idx < 2) {
            CharCreateKbPageEntry *entry = &kb->page_entries[page_idx];
            if (variant_override >= 0 && variant_override < 4)
                found_table = entry->char_tables[variant_override];
            else {
                int cur_var = entry->variant_idx;
                found_table = (cur_var >= 0 && cur_var < 4) ? entry->char_tables[cur_var] : 0;
            }
        }
    }
    if (found_table)
        return found_table;
    if ((g_CharCreate_KbGlobals.table_init_flags & 1u) == 0) {
        g_CharCreate_KbBgPath[1] = 0;
        g_CharCreate_KbBgPath[2] = 0;
        crt_register_atexit(g_CharCreate_KbFallbackCharTbl, CharCreate_KbCharTableDtor, g_CharCreate_KbCharTblAtExit);
        g_CharCreate_KbGlobals.table_init_flags |= 1u;
    }
    return g_CharCreate_KbFallbackCharTbl;
}
