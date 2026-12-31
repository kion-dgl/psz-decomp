// FUN_overlay_29__02198eb4 - readable. matched: src/ov029/FUN_overlay_29__02198eb4.c
/* Construct the Finjer idle AI state. */
#define OV_SELF_02198EB4
#include "psz_ov029.h"

void *EnemyArca_FinjerIdleStateCtor(unsigned int *state)
{
    EnemyArca_StateBaseCtor(state);
    state[0] = OV029_PTR_U32(g_EnemyArca_FinjerIdleStateVt);
    return state;
}
