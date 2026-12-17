// FUN_overlay_27__02199568 - readable. matched: src/ov027/FUN_overlay_27__02199568.c
/* Finish Armadillo curl-up: switch to rolled track 6, raise Y offset, and return to AI. */
#define OV_SELF_02199568
#include "psz_ov027.h"

void EnemyMakara_ArmadilloCurlUpUpdate(EnemyMakaraStateBase *state)
{
    void *actor = state->actor;
    EnemyMakaraVec3 part_offset;
    if (StageEvent_IsTrackEmpty(actor, 0)) {
        StageEvent_StartTrack(actor, 0, 6, ENEMY_MAKARA_FX_ONE, 0);
        part_offset.y = 5120;
        part_offset.x = 0;
        part_offset.z = 0;
        ModelPartList_SetPartOffset(actor, 0, &part_offset);
        StageStateMachine_QueueDefault(state->ai_ctrl);
    }
}
