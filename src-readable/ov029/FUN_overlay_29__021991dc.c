// FUN_overlay_29__021991dc - readable. matched: src/ov029/FUN_overlay_29__021991dc.c
/* Enter Korse death state: trigger self-destruct blast if armed, else normal death. */
#define OV_SELF_021991DC
#include "psz_ov029.h"

void EnemyArca_KorseDeathEnter(EnemyArcaTimedState *state)
{
    struct {
        EnemyArcaVec3 position;
        EnemyArcaVec3 zero;
        EnemyArcaMtx33 matrix33;
        EnemyArcaMtx43 matrix43;
    } frame;
    EnemyArcaKorseActor *actor = OV_PTR(EnemyArcaKorseActor *, state->actor);

    state->timer = g_EnemyArca_InvalidColliderHandle;
    if (actor->self_destruct_armed == 1) {
        void *model_slot;
        StageEvent_StartTrack(actor, 0, 7, ENEMY_ARCA_FX_ONE, 0);
        EnemyArca_KorseSpawnBlastFx(actor);
        ModelPartList_SetPartVisible(actor, 0, 0);
        StageActor_LockFxBit(actor, 1);
        state->timer = EffectPool_AllocSlot(actor, 1, 0, 0);
        model_slot = G9Actor_GetModelSlot(actor, 0);
        if (!model_slot)
            return;
        if (!G10_ModelGetJointTransform(model_slot, 0, &frame.matrix43, &frame.matrix33))
            return;
        FbMem_ZeroBytes(&frame.zero, 12u);
        NITRO_V4_MtxMultVec43(&frame.zero, &frame.matrix43, &frame.zero);
        frame.position.x = frame.zero.x;
        frame.position.y = frame.zero.y;
        frame.position.z = frame.zero.z;
        ColliderPool_SetSlotPos(actor, state->timer, &frame.position);
    } else
        StageEvent_StartTrack(actor, 0, 6, ENEMY_ARCA_FX_ONE, 0);
    G9EnemyPart_SetHitFlag(actor, 0, 0);
}
