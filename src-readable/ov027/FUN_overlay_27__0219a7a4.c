// FUN_overlay_27__0219a7a4 - readable. matched: src/ov027/FUN_overlay_27__0219a7a4.c
/* Enter the Mole rock-throw attack: skip windup if countering, otherwise wait first. */
#define OV_SELF_0219A7A4
#include "psz_ov027.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyMakara_MoleRockEnter(EnemyMakaraTimedState *state)
{
    EnemyMakaraMoleAi *ai = OV_PTR(EnemyMakaraMoleAi *, state->ai_ctrl);
    state->phase = 0;
    int is_counter = OV_BOOL_TEST(ai->ai_flags & 1);
    if (is_counter) {
        state->timer = 1;
        StageEvent_StartTrack(state->actor, 0, 5, ENEMY_MAKARA_FX_ONE, 0);
    } else {
        state->timer = 0;
        StageEvent_StartTrack(state->actor, 0, 1, ENEMY_MAKARA_FX_ONE, 0);
    }
}

#ifdef __cplusplus
}
#endif
