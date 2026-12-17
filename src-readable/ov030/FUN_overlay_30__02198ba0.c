// FUN_overlay_30__02198ba0 - readable. matched: src/ov030/FUN_overlay_30__02198ba0.c
/* Deleting destructor for the Eulad idle AI state. */
#define OV_SELF_02198BA0
#include "psz_ov030.h"

char *EnemyShrine_EuladIdleDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
