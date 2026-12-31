// FUN_overlay_12__02120664 - readable. matched: src/ov012/FUN_overlay_12__02120664.c
/* Commit selected NPC allies from the optional recruitment child widget. */
#define OV_SELF_02120664
#include "psz_ov012_a.h"

void CityFacA_QuestListCommitNpcParty(char *self) { if(OV012A_DEREF_VPTR(self+ 3016)) CityFacA_NpcPartyApplyChatMasks(); }
