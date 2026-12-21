// FUN_overlay_29__0219af28 - readable. matched: src/ov029/FUN_overlay_29__0219af28.c
/* Construct the Arkzein approach AI state. */
#define OV_SELF_0219AF28
#include "psz_ov029.h"

void *EnemyArca_ArkzeinApproachStateCtor(unsigned int *state)
{
    EnemyArca_StateBaseCtor(state);
    state[0] = OV029_PTR_U32(g_EnemyArca_ArkzeinApproachStateVt);
    return state;
}
