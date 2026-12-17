// FUN_overlay_12__021228d4 - readable. matched: src/ov012/FUN_overlay_12__021228d4.c
/* Return nonzero when the recruited NPC count equals the party slot cap. */
#define OV_SELF_021228D4
#define OV012A_V_G_CITYFACA_NPCPARTYSTATE_6
#include "psz_ov012_a.h"

int CityFacA_NpcPartyIsFull(void) { unsigned int *state=g_CityFacA_NpcPartyState; return state[2]==state[0]; }
