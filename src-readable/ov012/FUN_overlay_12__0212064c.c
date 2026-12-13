// FUN_overlay_12__0212064c - readable. matched: src/ov012/FUN_overlay_12__0212064c.c
/* Query whether the optional NPC recruitment child meets minimum party count. */
#define OV_SELF_0212064C
#include "psz_ov012_a.h"

int CityFacA_QuestListHasMinNpcCount(char *self) { void *child=OV012A_DEREF_VPTR(self+ 3016); if(child) return CityFacA_NpcMenuCursorPastMin(child); return 0; }
