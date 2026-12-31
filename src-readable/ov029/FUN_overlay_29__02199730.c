// FUN_overlay_29__02199730 - readable. matched: src/ov029/FUN_overlay_29__02199730.c
/* Construct the Korse aim AI state. */
#define OV_SELF_02199730
#include "psz_ov029.h"

void *EnemyArca_KorseAimStateCtor(unsigned int *state)
{
    EnemyArca_StateBaseCtor(state);
    state[0] = OV029_PTR_U32(g_EnemyArca_KorseAimStateVt);
    return state;
}
