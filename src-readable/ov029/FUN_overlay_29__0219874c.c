// FUN_overlay_29__0219874c - readable. matched: src/ov029/FUN_overlay_29__0219874c.c
/* Deleting destructor for the Finjer idle AI state. */
#define OV_SELF_0219874C
#include "psz_ov029.h"

char *EnemyArca_FinjerIdleDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
