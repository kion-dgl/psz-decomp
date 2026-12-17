// FUN_overlay_12__021224cc - readable. matched: src/ov012/FUN_overlay_12__021224cc.c
/* Count available NPC entries and initialize cursor to the first enabled slot. */
#define OV_SELF_021224CC
#define OV012A_V_G_CITYFACA_NPCCANDIDATETABLE_2
#include "psz_ov012_a.h"

void CityFacA_NpcMenuInitVisibleCount(CityFacA_S_021224CC *p, int limit) {
    while (!g_CityFacA_NpcCandidateTable[p->idx].enabled || p->idx > limit) {
        if (p->idx > limit) p->idx = 0;
        if (p->idx != 4 && !g_CityFacA_NpcCandidateTable[p->idx].enabled)
            p->idx++;
        if (p->idx >= limit) break;
    }
}
