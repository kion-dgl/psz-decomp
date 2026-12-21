// FUN_overlay_29__0219a0ec - readable. matched: src/ov029/FUN_overlay_29__0219a0ec.c
/* Deleting destructor for the Korse strafe AI state. */
#define OV_SELF_0219A0EC
#include "psz_ov029.h"

char *EnemyArca_KorseStrafeDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
