// FUN_overlay_29__02198608 - readable. matched: src/ov029/FUN_overlay_29__02198608.c
/* Deleting destructor for the Finjer attack AI state. */
#define OV_SELF_02198608
#include "psz_ov029.h"

char *EnemyArca_FinjerAttackDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
