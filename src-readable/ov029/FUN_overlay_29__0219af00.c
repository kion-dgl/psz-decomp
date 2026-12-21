// FUN_overlay_29__0219af00 - readable. matched: src/ov029/FUN_overlay_29__0219af00.c
/* Construct the Arkzein missile salvo AI state. */
#define OV_SELF_0219AF00
#include "psz_ov029.h"

void *EnemyArca_ArkzeinMissileStateCtor(unsigned int *state)
{
    EnemyArca_StateBaseCtor(state);
    state[0] = OV029_PTR_U32(g_EnemyArca_ArkzeinMissileStateVt);
    return state;
}
