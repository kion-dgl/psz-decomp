// FUN_overlay_30__02197fdc - readable. matched: src/ov030/FUN_overlay_30__02197fdc.c
/* Enter Eulid attack state: choose normal or enraged attack track and mark AI busy. */
#define OV_SELF_02197FDC
#include "psz_ov030.h"

typedef struct EulidAttackFrame {
    EnemyShrineVec3 delta;
    EnemyShrineVec3 target;
    EnemyShrineVec3 origin;
} EulidAttackFrame;

void EnemyShrine_EulidAttackEnter(EnemyShrineStateBase *state)
{
    EulidAttackFrame frame;
    EnemyShrineActor *actor = state->actor;
    EnemyShrineSimpleAi *ai = OV_PTR(EnemyShrineSimpleAi *, state->ai_ctrl);
    int anim_id = 4;

    if (EnemyShrine_EulidIsEnraged(actor) == 1) {
        unsigned long long rng_val;
        OV030_RNG_STEP(rng_val);
        if (OV030_RNG_MOD(rng_val, 100ull) < 50u)
            anim_id = 5;
        else {
            frame.origin = actor->pos;
            if (EnemyShrine_EulidAiGetTargetPos(ai, &frame.target) == 1) {
                frame.delta.x = frame.target.x - frame.origin.x;
                frame.delta.y = frame.target.y - frame.origin.y;
                frame.delta.z = frame.target.z - frame.origin.z;
                if (EnemyShrine_EulidCalcYawDiff(actor, &frame.delta) > ENEMY_SHRINE_FX_ONE)
                    anim_id = 5;
            }
        }
    }
    StageEvent_StartTrack(actor, 0, anim_id, ENEMY_SHRINE_FX_ONE, 0);
    ai->next_action = 1;
}
