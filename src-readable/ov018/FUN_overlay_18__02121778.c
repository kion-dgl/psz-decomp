// FUN_overlay_18__02121778 - readable. matched: src/ov018/FUN_overlay_18__02121778.c
/* Return the active character glyph table for the current page, lazily initializing a fallback. */
#define OV_SELF_02121778
#define OV018_ARM_ATEXIT
#include "psz_ov018.h"

void *WirelessMenu_KbGetActiveCharTable(WirelessMenuKbLookupView *kb, int variant_override)
{
    void *found_tbl = 0;
    if (kb->region_id == 0) {
        int page_slot = kb->page_idx;
        if (page_slot >= 0 && page_slot < 2) {
            WirelessMenuKbPageEntry *page = &kb->pages[page_slot];
            if (variant_override >= 0 && variant_override < 4)
                found_tbl = page->char_tables[variant_override];
            else {
                int cur_variant = page->variant_index;
                found_tbl = (cur_variant >= 0 && cur_variant < 4) ? page->char_tables[cur_variant] : 0;
            }
        }
    }
    if (found_tbl)
        return found_tbl;
    if ((g_WirelessMenu_KbGlobals.chartbl_init_guard & 1) == 0) {
        g_WirelessMenu_KbFallbackHeader.fallback_data = 0;
        g_WirelessMenu_KbFallbackHeader.fallback_count = 0;
        crt_register_atexit(g_WirelessMenu_KbFallbackCharTbl, WirelessMenu_KbCharTableDtor,
                            g_WirelessMenu_KbCharTblAtExitNode);
        g_WirelessMenu_KbGlobals.chartbl_init_guard |= 1;
    }
    return g_WirelessMenu_KbFallbackCharTbl;
}
