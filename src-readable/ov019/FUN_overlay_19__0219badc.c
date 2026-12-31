// FUN_overlay_19__0219badc - readable. matched: src/ov019/FUN_overlay_19__0219badc.c
/* Update the crystal-laser state through turning, charging, firing at the target crystal, and triggering crystal pairs. */
#define OV_SELF_0219BADC
#include "psz_ov019.h"

void BossDarkFalz_CrystalLaserUpdate(char *state)
{
    char *actor = OV_PTR_AT(char *, state, 4);
    char *target_crystal;
    BossDarkFalzVec3 aim_dir, sfx_pos;

    if (StageEvent_IsTrackComplete(actor, 0)) {
        OV_U32_AT(state, 12)++;
        switch (OV_U32_AT(state, 12)) {
        case 1:
            BossDarkFalz_CrystalLaserSpawnCharge(state);
            StageEvent_StartTrack(OV_VPTR_AT(state, 4), 0, 12, DF_FX_ONE, 0);
            break;
        case 2:
            StageEvent_StartTrack(OV_VPTR_AT(state, 4), 0, 13, DF_FX_ONE, 0);
            break;
        case 3:
            BossDarkFalz_CrystalLaserTriggerPairs(state);
            StageEvent_StartTrack(OV_VPTR_AT(state, 4), 0, 15, DF_FX_ONE, 0);
            break;
        case 4:
            StageEvent_StartTrack(OV_VPTR_AT(state, 4), 0, 16, DF_FX_ONE, 0);
            break;
        case 5:
            StageStateMachine_QueueDefault(OV_VPTR_AT(state, 8));
            break;
        }
    }
    if (OV_U32_AT(state, 12) > 5)
        StageStateMachine_QueueDefault(OV_VPTR_AT(state, 8));
    if (BossDarkFalz_ConsumeLaserFireFlag(actor) == 1)
        BossDarkFalz_CrystalLaserFireBeam(state);
    if (OV_U32_AT(state, 12) < 1) {
        target_crystal = OV_CPTR(BossDarkFalz_FindCrystalBySlot(actor, OV_S32_AT(state, 16)));
        if (target_crystal) {
            aim_dir = OV_PTR_AT(BossDarkFalzVec3, target_crystal, 12);
            aim_dir.y = 0;
            BossDarkFalz_TurnAndMoveTowardDir(actor, &aim_dir);
        }
    }
    if (BossDarkFalz_HasAudioTriggerFlag(actor) == 1) {
        sfx_pos = OV_PTR_AT(BossDarkFalzVec3, actor, 0x38);
        StageAudio_PlaySfxAtPos(actor, 29, 2, &sfx_pos, 1);
    }
}
