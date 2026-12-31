// FUN_overlay_12__021205ec - readable. matched: src/ov012/FUN_overlay_12__021205ec.c
/* Return the active cursor index for the specified guild list selector mode. */
#define OV_SELF_021205EC
#include "psz_ov012_a.h"

unsigned int CityFacA_QuestListGetCursorIndex(char *self, unsigned int selector) { if(selector-2<=1) return OV012A_DEREF_U32(self+ 3028); return OV012A_DEREF_U32(self+12); }
