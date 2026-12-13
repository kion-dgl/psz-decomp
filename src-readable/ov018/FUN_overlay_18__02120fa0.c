// FUN_overlay_18__02120fa0 - readable. matched: src/ov018/FUN_overlay_18__02120fa0.c
/* Find the first index of a glyph value inside a keyboard character table, or -1 if absent. */
#define OV_SELF_02120FA0
#include "psz_ov018.h"

#ifdef __cplusplus
extern "C" {
#endif

int WirelessMenu_KbCharTableFind(WirelessMenuKbCharTable *char_tbl, unsigned short target_glyph)
{
    int found_idx = -1;
    if (char_tbl->glyphs) {
        for (int idx = 0; idx < char_tbl->count; idx++) {
            if (char_tbl->glyphs[idx] == target_glyph) {
                found_idx = idx;
                break;
            }
        }
    }
    return found_idx;
}

#ifdef __cplusplus
}
#endif
