// FUN_overlay_29__0219a130 - readable. matched: src/ov029/FUN_overlay_29__0219a130.c
/* Deleting destructor for the Korse flinch AI state. */
#define OV_SELF_0219A130
#include "psz_ov029.h"

char *EnemyArca_KorseFlinchDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
