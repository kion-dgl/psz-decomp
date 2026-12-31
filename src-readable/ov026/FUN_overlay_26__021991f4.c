// FUN_overlay_26__021991f4 - readable. matched: src/ov026/FUN_overlay_26__021991f4.c
/* Enter Reyhound spawn state: step back along forward vector, store entry velocity, and start spawn anim. */
#define OV_SELF_021991F4
#include "psz_ov026.h"

void EnemyRioh_ReyhoundSpawnEnter(EnemyRiohTargetState *state)
{
    void *actor = state->actor;
    EnemyRiohVec3 direction;
    EnemyRiohVec3 rotated;
    EnemyRiohVec3 scaled;
    int scale = 0;

    G8EnemyActor_GetForward(actor, &direction);
    scale = g_EnemyRioh_ReyhoundSpawnOffset[0];
    direction.x = OV026_FX_MUL(direction.x, scale);
    direction.y = OV026_FX_MUL(direction.y, scale);
    direction.z = OV026_FX_MUL(direction.z, scale);
    rotated = direction;
    Math_RotateVecY(&rotated, ENEMY_RIOH_ANGLE_HALF);
    EnemyRioh_ReyhoundStepMove(actor, &rotated);
    if (direction.x || direction.y || direction.z)
        StageVec3_NormalizeHw(&direction, &direction);
    scale = g_EnemyRioh_ReyhoundSpawnOffset[1];
    scaled.x = OV026_FX_MUL(direction.x, scale);
    scaled.y = OV026_FX_MUL(direction.y, scale);
    scaled.z = OV026_FX_MUL(direction.z, scale);
    state->target_pos = scaled;
    StageEvent_StartTrack(actor, 0, 0, ENEMY_RIOH_FX_ONE, 0);
    ColliderList_SetSlotActive(actor, 0, 0);
}
