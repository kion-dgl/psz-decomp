// FUN_overlay_12__021222e4 - readable. matched: src/ov012/FUN_overlay_12__021222e4.c
/* Handle B-button removal of the most recently recruited NPC ally. */
#define OV_SELF_021222E4
#define OV012A_V_G_CITYFACA_NPCPARTYSTATE_4
#define OV012A_V_G_CITYFACA_NPCCANDIDATETABLE_7
#include "psz_ov012_a.h"

void CityFacA_NpcMenuHandleRemove(struct CityFacA_Self_22e4_021222E4 *self) {
    int i;
    if (Pad_IsRepeatPressed(2)) {
        if (g_CityFacA_NpcPartyState.count > g_CityFacA_NpcPartyState.min_cnt) {
            for (i = 0; i < g_CityFacA_NpcPartyState.total; i++) {
                if (g_CityFacA_NpcSelectedIds[g_CityFacA_NpcPartyState.count - 1] == g_CityFacA_NpcCandidateTable[i].key) {
                    g_CityFacA_NpcCandidateTable[i].avail = 1;
                    break;
                }
            }
            if (g_CityFacA_NpcPartyState.count > 0) g_CityFacA_NpcPartyState.count--;
            g_CityFacA_NpcSelectedIds[g_CityFacA_NpcPartyState.count] = 0;
            self->dirty = 1;
        }
        self->sel = 0;
        if (!g_CityFacA_NpcCandidateTable[self->sel].avail)
            CityFacA_NpcMenuStepDown(self, g_CityFacA_NpcPartyState.total);
    }
}
