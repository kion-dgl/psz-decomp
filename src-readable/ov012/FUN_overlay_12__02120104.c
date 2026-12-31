// FUN_overlay_12__02120104 - readable. matched: src/ov012/FUN_overlay_12__02120104.c
/* Render the optional NPC party recruitment child widget. */
#define OV_SELF_02120104
#include "psz_ov012_a.h"

void CityFacA_QuestListDrawNpcChild(char *self) { void *child=OV012A_DEREF_VPTR(self+ 3016); if(child) CityFacA_NpcMenuDrawSprites(child); }
