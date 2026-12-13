// FUN_overlay_29__0219aeb0 - readable. matched: src/ov029/FUN_overlay_29__0219aeb0.c
/* Construct the Arkzein death AI state. */
#define OV_SELF_0219AEB0
#include "psz_ov029.h"

void *EnemyArca_ArkzeinDeathStateCtor(unsigned int *state)
{
    EnemyArca_StateBaseCtor(state);
    state[0] = OV029_PTR_U32(g_EnemyArca_ArkzeinDeathStateVt);
    return state;
}
