// FUN_overlay_30__02198a24 - readable. matched: src/ov030/FUN_overlay_30__02198a24.c
/* Deleting destructor for the Eulad attack AI state. */
#define OV_SELF_02198A24
#include "psz_ov030.h"

char *EnemyShrine_EuladAttackDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
