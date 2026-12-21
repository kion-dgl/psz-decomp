// FUN_overlay_30__02198e98 - readable. matched: src/ov030/FUN_overlay_30__02198e98.c
/* Deleting destructor for the Eulad strafe AI state. */
#define OV_SELF_02198E98
#include "psz_ov030.h"

char *EnemyShrine_EuladStrafeDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
