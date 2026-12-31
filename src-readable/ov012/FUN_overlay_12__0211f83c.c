// FUN_overlay_12__0211f83c - readable. matched: src/ov012/FUN_overlay_12__0211f83c.c
/* Rebuild quest list rows and update the visible scroll window. */
#define OV_SELF_0211F83C
#include "psz_ov012_a.h"

void CityFacA_QuestListRefreshWindow(int *p) {
    int rem, val;
    CityFacA_QuestListPopulateRows(p);
    rem = 8 - p[4];
    val = p[174];
    p[0xbd8 / 4] = 0;
    CityFacA_ScrollWindowConfigure(OV_CPTR(p) + 3020, val, rem, 0);
    p[0xbdc / 4] = 1;
}
