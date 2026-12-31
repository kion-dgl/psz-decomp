// FUN_overlay_27__0219a904 - readable. matched: src/ov027/FUN_overlay_27__0219a904.c
/* Enter the Mole burrow-spawn state: sink model underground and disable collider. */
#define OV_SELF_0219A904
#include "psz_ov027.h"

void EnemyMakara_MoleBurrowEnter(EnemyMakaraMoleBurrowState *state)
{
    EnemyMakaraBurrowFrame frame;
    EnemyMakaraActorBase *actor;
    EnemyMakaraMoleAi *ai;
    state->phase = 0;
    state->timer = 0;
    actor = OV_PTR(EnemyMakaraActorBase *, state->actor);
    ai = OV_PTR(EnemyMakaraMoleAi *, state->ai_ctrl);
    frame.position = g_EnemyMakara_ZeroVec;
    frame.duration = 0x1e000;
    Fx32_MulToDst(&frame.scaled, &g_EnemyMakara_MoleBurrowDepthRate, &frame.duration);
    frame.position.y = actor->pos.y - frame.scaled;
    state->offset = frame.position;
    ModelPartList_SetPartOffset(actor, 0, &state->offset);
    StageActor_LockFxBit(actor, 1);
    StageActor_ClearStateFlagBit3(actor);
    StageEvent_StartTrack(actor, 0, 3, ENEMY_MAKARA_FX_ONE, 0);
    ColliderList_SetSlotActive(actor, 0, 0);
    ai->ai_flags |= 4;
}
