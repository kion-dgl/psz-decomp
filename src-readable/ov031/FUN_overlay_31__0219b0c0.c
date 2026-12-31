// FUN_overlay_31__0219b0c0 - readable. matched: src/ov031/FUN_overlay_31__0219b0c0.c
/* Dispatch Mother Core animation events (phase-2 descent, meteors, Trinity combo). */
#define OV_SELF_0219B0C0
#include "psz_ov031.h"

void BossMother_CoreHandleEvent(void *core, int event_id)
{
    switch (event_id) {
    case 0:
        BossMother_CoreEnterPhase2(core);
        break;
    case 10: {
        int slot;
        for (slot = 0; slot <= 3; slot++) {
            void *player = ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_BossMother_FieldActorMgr, slot));
            if (player && G8Actor_IsReadyForWarp(player))
                BossMother_CoreLaunchPlayerMeteor(core, &slot);
        }
        break;
    }
    case 2:
        BossMother_CoreStartFormation(core);
        break;
    case 4:
        BossMother_CoreCommitCombo(core);
        break;
    }
}
