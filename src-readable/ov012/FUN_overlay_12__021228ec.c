// FUN_overlay_12__021228ec - readable. matched: src/ov012/FUN_overlay_12__021228ec.c
/* Return nonzero when the cursor index is at or past the minimum NPC count. */
#define OV_SELF_021228EC
#include "psz_ov012_a.h"

int CityFacA_NpcMenuCursorPastMin(signed char *self) { return self[4]>=g_CityFacA_NpcPartyState[1]; }
