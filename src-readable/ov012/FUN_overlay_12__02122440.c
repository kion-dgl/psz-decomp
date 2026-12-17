// FUN_overlay_12__02122440 - readable. matched: src/ov012/FUN_overlay_12__02122440.c
/* Move the NPC recruitment cursor upward to the previous enabled entry. */
#define OV_SELF_02122440
#define OV012A_V_G_CITYFACA_NPCPARTYSTATE_7
#define OV012A_V_G_CITYFACA_NPCCANDIDATETABLE_5
#include "psz_ov012_a.h"

void CityFacA_NpcMenuStepUp(signed char *p, int wrap) {
    int i;
    int old = p[4];
    int category = old >= g_CityFacA_NpcPartyState[1];
    int found = 0;
    for (i = 0; i < 4; i++) {
        p[4]--;
        if (p[4] < 0) {
            p[4] = wrap;
            found = 1;
            break;
        }
        if (g_CityFacA_NpcCandidateTable[p[4] * 2 + 1]) {
            found = 1;
            break;
        }
    }
    if (!found)
        p[4] = old;
    if (old != p[4]) {
        int now = p[4] >= g_CityFacA_NpcPartyState[1];
        if (category != now || category != 1)
            StageAudio_PlayCue(0, 2, 0, 0, -1);
    }
}
