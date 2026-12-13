// FUN_overlay_12__0212293c - readable. matched: src/ov012/FUN_overlay_12__0212293c.c
/* Synchronize recruited NPC slot flags with the active party roster table. */
#define OV_SELF_0212293C
#define OV012A_V_G_CITYFACA_NPCPARTYSTATE_5
#define OV012A_V_G_CITYFACA_NPCSELECTEDIDS_2
#define OV012A_V_G_CITYFACA_NPCCANDIDATETABLE_8
#include "psz_ov012_a.h"

void CityFacA_NpcPartySyncSelections(void) {
    int i;
    for (i = 0; i < 4; i++) {
        g_CityFacA_NpcCandidateTable[i].a = ~0U;
        g_CityFacA_NpcCandidateTable[i].b = 0;
    }
    for (i = 0; i < 3; i++)
        g_CityFacA_NpcSelectedIds[i] = 0;
    g_CityFacA_NpcPartyState[1] = 0;
    g_CityFacA_NpcPartyState[2] = 0;
    g_CityFacA_NpcPartyState[0] = 0;
}
