// FUN_overlay_12__0211f13c - readable. matched: src/ov012/FUN_overlay_12__0211f13c.c
/* Reset a quest list handle pair to invalid sentinels and clear state. */
#define OV_SELF_0211F13C
#include "psz_ov012_a.h"

void *CityFacA_QuestListSlotReset(unsigned int *self) { self[0]=~0u; self[1]=0; self[2]=~0u; return self; }
