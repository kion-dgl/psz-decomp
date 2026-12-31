// FUN_overlay_29__02198298 - readable. matched: src/ov029/FUN_overlay_29__02198298.c
/* Deleting destructor for the Finjer death AI state. */
#define OV_SELF_02198298
#include "psz_ov029.h"

char *EnemyArca_FinjerDeathDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
