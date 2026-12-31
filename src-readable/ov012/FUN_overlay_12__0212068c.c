// FUN_overlay_12__0212068c - readable. matched: src/ov012/FUN_overlay_12__0212068c.c
/* Return nonzero when the mission list contains at least one entry. */
#define OV_SELF_0212068C
#include "psz_ov012_a.h"

int CityFacA_QuestListHasMissions(char *self) { return OV012A_DEREF_S32(self+ 696)>0; }
