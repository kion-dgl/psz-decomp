// FUN_overlay_12__02122250 - readable. matched: src/ov012/FUN_overlay_12__02122250.c
/* Handle confirm/cancel input to add or remove an NPC from the party. */
#define OV_SELF_02122250
#define OV012A_V_G_CITYFACA_NPCPARTYSTATE_3
#define OV012A_V_G_CITYFACA_NPCCANDIDATETABLE_6
#include "psz_ov012_a.h"

int CityFacA_NpcMenuHandleToggle(struct CityFacA_Self_2250_02122250 *self) {
    int count, n;
    if ((!InputPad_TestHeldMask(2) || !Pad_IsRepeatPressed(2)) && Pad_IsRepeatPressed(1)) {
        count = g_CityFacA_NpcPartyState.count;
        if (count < 3) {
            n = g_CityFacA_NpcPartyState.total;
            if (self->sel < n) {
                g_CityFacA_NpcSelectedIds[count] = g_CityFacA_NpcCandidateTable[self->sel].key;
                g_CityFacA_NpcCandidateTable[self->sel].avail = 0;
                g_CityFacA_NpcPartyState.count = count + 1;
                CityFacA_NpcMenuStepDown(self, n);
                self->dirty = 1;
                StageAudio_PlayCue(0, 0, 0, 0, -1);
                return 0;
            }
        }
        StageAudio_PlayCue(0, 5, 0, 0, -1);
    }
    return 1;
}
