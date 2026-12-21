// FUN_overlay_12__02120634 - readable. matched: src/ov012/FUN_overlay_12__02120634.c
/* Query whether the optional NPC recruitment child has reached full capacity. */
#define OV_SELF_02120634
#include "psz_ov012_a.h"

int CityFacA_QuestListIsNpcPartyFull(char *self) { if(OV012A_DEREF_VPTR(self+ 3016)) return CityFacA_NpcPartyIsFull(); return 0; }
