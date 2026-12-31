// FUN_overlay_30__02198210 - readable. matched: src/ov030/FUN_overlay_30__02198210.c
/* Deleting destructor for the Eulid idle AI state. */
#define OV_SELF_02198210
#include "psz_ov030.h"

char *EnemyShrine_EulidIdleDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
