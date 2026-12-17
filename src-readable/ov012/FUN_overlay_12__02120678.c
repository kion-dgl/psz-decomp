// FUN_overlay_12__02120678 - readable. matched: src/ov012/FUN_overlay_12__02120678.c
/* Return nonzero when the standard quest list contains at least one entry. */
#define OV_SELF_02120678
#include "psz_ov012_a.h"

int CityFacA_QuestListHasQuests(char *self) { return OV012A_DEREF_S32(self+ 436)>0; }
