// FUN_overlay_29__02198e8c - readable. matched: src/ov029/FUN_overlay_29__02198e8c.c
/* Construct the Finjer flinch AI state. */
#define OV_SELF_02198E8C
#include "psz_ov029.h"

void *EnemyArca_FinjerFlinchStateCtor(unsigned int *state)
{
    EnemyArca_StateBaseCtor(state);
    state[0] = OV029_PTR_U32(g_EnemyArca_FinjerFlinchStateVt);
    return state;
}
