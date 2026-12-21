// FUN_overlay_29__021996f4 - readable. matched: src/ov029/FUN_overlay_29__021996f4.c
/* Construct the Korse death AI state. */
#define OV_SELF_021996F4
#include "psz_ov029.h"

void *EnemyArca_KorseDeathStateCtor(unsigned int *state)
{
    EnemyArca_StateBaseCtor(state);
    state[0] = OV029_PTR_U32(g_EnemyArca_KorseDeathStateVt);
    return state;
}
