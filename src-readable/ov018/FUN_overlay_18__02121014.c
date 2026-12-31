// FUN_overlay_18__02121014 - readable. matched: src/ov018/FUN_overlay_18__02121014.c
/* Initialize a keyboard page entry with null grid, null character tables, and zero variant. */
#define OV_SELF_02121014
#include "psz_ov018.h"

void *WirelessMenu_KbPageEntryCtor(unsigned int *entry_words)
{
    int tbl_idx;
    entry_words[0] = 0;
    FbMem_ZeroBytes(entry_words + 1, 16);
    entry_words[5] = 0;
    for (tbl_idx = 0; tbl_idx < 4; tbl_idx++)
        entry_words[tbl_idx + 1] = 0;
    return entry_words;
}
