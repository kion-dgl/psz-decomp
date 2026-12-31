// FUN_overlay_29__021996cc - readable. matched: src/ov029/FUN_overlay_29__021996cc.c
/* Construct the Korse strafe AI state. */
#define OV_SELF_021996CC
#include "psz_ov029.h"

void *EnemyArca_KorseStrafeStateCtor(unsigned int *state)
{
    EnemyArca_StateBaseCtor(state);
    state[0] = OV029_PTR_U32(g_EnemyArca_KorseStrafeStateVt);
    return state;
}
