// FUN_overlay_29__02198edc - readable. matched: src/ov029/FUN_overlay_29__02198edc.c
/* Construct the Finjer attack AI state. */
#define OV_SELF_02198EDC
#include "psz_ov029.h"

void *EnemyArca_FinjerAttackStateCtor(unsigned int *state)
{
    EnemyArca_StateBaseCtor(state);
    state[0] = OV029_PTR_U32(g_EnemyArca_FinjerAttackStateVt);
    return state;
}
