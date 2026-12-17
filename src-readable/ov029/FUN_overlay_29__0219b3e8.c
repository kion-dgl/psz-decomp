// FUN_overlay_29__0219b3e8 - readable. matched: src/ov029/FUN_overlay_29__0219b3e8.c
/* Return whether Arkzein AI should stay in its current state rather than re-deciding. */
#define OV_SELF_0219B3E8
#include "psz_ov029.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyArca_ArkzeinAiIsBusy(EnemyArcaArkzeinAi *ai)
{
    void *cur_state = ai->current_state;
    if (OV029_CPP_BOOL_EQ(cur_state == ai->default_state))
        return 0;
    if (OV029_CPP_BOOL_EQ(ai->state_idle == cur_state)) {
        if (!StageActor_RandRange(ai->actor, 10u))
            return 0;
    } else if (OV029_CPP_BOOL_EQ(ai->state_approach == cur_state)) {
        if (!StageActor_RandRange(ai->actor, 10u))
            return 0;
    }
    return 1;
}

#ifdef __cplusplus
}
#endif
