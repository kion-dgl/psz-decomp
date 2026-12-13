// FUN_overlay_15__0212de98 - readable. matched: src/ov015/FUN_overlay_15__0212de98.c
/* Map a visible row offset to its absolute manual settings item index. */
#define OV_SELF_0212DE98
#define OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_14
#include "psz_ov015_a.h"

int WifiPlayA_ManualSettingsRowToItem(int offset) { int q = FX_DivS32(g_WifiPlayA_ManualSettingsState.scroll, 29); return q + offset; }
