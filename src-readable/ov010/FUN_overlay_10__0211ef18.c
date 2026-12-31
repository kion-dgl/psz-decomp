// FUN_overlay_10__0211ef18 - readable. matched: src/ov010/FUN_overlay_10__0211ef18.c
/* Return the active key-code grid pointer for either the main character area or bottom bar. */
#define OV_SELF_0211EF18
#include "psz_ov010.h"

typedef struct KbPageStrideRecord {
    unsigned int words[6];
} KbPageStrideRecord;

unsigned int WifiMenu_Kb_GetActiveKeyGrid(unsigned int *kb)
{
    int zone = OV_S32(kb[37]);

    if (zone == 0) {
        int pageIdx = OV_S32(kb[38]);
        if (pageIdx >= 0 && pageIdx < 2)
            return OV_PTR(KbPageStrideRecord *, kb)[pageIdx].words[3];
    } else if (zone == 1)
        return kb[15];
    return 0;
}
