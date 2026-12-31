// FUN_overlay_29__02198ea0 - readable. matched: src/ov029/FUN_overlay_29__02198ea0.c
/* Construct the Finjer death AI state. */
#define OV_SELF_02198EA0
#include "psz_ov029.h"

void *EnemyArca_FinjerDeathStateCtor(unsigned int *state)
{
    EnemyArca_StateBaseCtor(state);
    state[0] = OV029_PTR_U32(g_EnemyArca_FinjerDeathStateVt);
    return state;
}
