// FUN_overlay_30__02198498 - readable. matched: src/ov030/FUN_overlay_30__02198498.c
/* Deleting destructor for the Eulid move AI state. */
#define OV_SELF_02198498
#include "psz_ov030.h"

char *EnemyShrine_EulidMoveDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
