// FUN_overlay_15__0212b454 - readable. matched: src/ov015/FUN_overlay_15__0212b454.c
/* Update lock and signal-strength sprites for a visible AP list row. */
#define OV_SELF_0212B454
#define OV015A_V_G_WIFIPLAYA_APLISTSTATE_2
#include "psz_ov015_a.h"

void WifiPlayA_ApListUpdateRowIcons(int row, int index) {
    if (row < g_WifiPlayA_ApListState.state->count) {
        WifiPlayA_Sprite_0212B454 *sp = g_WifiPlayA_ApListState.state->s10[index];
        sp->fld_4 = (sp->fld_4 & ~0x3ff) | g_WifiPlayA_ApListState.state->tbl42[g_WifiPlayA_ApListState.state->recs[row].fld_28];
        sp = g_WifiPlayA_ApListState.state->s24[index];
        sp->fld_4 = (sp->fld_4 & ~0x3ff) | g_WifiPlayA_ApListState.state->tbl48[g_WifiPlayA_ApListState.state->recs[row].fld_26];
    }
}
