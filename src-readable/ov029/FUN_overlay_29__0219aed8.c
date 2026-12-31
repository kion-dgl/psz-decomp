// FUN_overlay_29__0219aed8 - readable. matched: src/ov029/FUN_overlay_29__0219aed8.c
/* Construct the Arkzein homing orb attack AI state. */
#define OV_SELF_0219AED8
#include "psz_ov029.h"

void *EnemyArca_ArkzeinOrbShotStateCtor(unsigned int *state)
{
    EnemyArca_StateBaseCtor(state);
    state[0] = OV029_PTR_U32(g_EnemyArca_ArkzeinOrbShotStateVt);
    return state;
}
