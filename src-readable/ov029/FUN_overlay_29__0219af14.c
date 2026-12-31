// FUN_overlay_29__0219af14 - readable. matched: src/ov029/FUN_overlay_29__0219af14.c
/* Construct the Arkzein idle AI state. */
#define OV_SELF_0219AF14
#include "psz_ov029.h"

void *EnemyArca_ArkzeinIdleStateCtor(unsigned int *state)
{
    EnemyArca_StateBaseCtor(state);
    state[0] = OV029_PTR_U32(g_EnemyArca_ArkzeinIdleStateVt);
    return state;
}
