// FUN_overlay_12__021206a0 - readable. matched: src/ov012/FUN_overlay_12__021206a0.c
/* Return nonzero if either the current flag or any list row is selectable. */
#define OV_SELF_021206A0
#include "psz_ov012_a.h"

int CityFacA_QuestListHasAnySelectable(unsigned int *self) { if(self[12]) return 1; return CityFacA_QuestListCountSelectable(self); }
