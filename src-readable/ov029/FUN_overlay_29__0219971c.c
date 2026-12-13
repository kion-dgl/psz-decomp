// FUN_overlay_29__0219971c - readable. matched: src/ov029/FUN_overlay_29__0219971c.c
/* Construct the Korse shoot AI state. */
#define OV_SELF_0219971C
#include "psz_ov029.h"

void *EnemyArca_KorseShootStateCtor(unsigned int *state)
{
    EnemyArca_StateBaseCtor(state);
    state[0] = OV029_PTR_U32(g_EnemyArca_KorseShootStateVt);
    return state;
}
