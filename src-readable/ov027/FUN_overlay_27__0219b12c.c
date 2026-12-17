// FUN_overlay_27__0219b12c - readable. matched: src/ov027/FUN_overlay_27__0219b12c.c
/* Deleting destructor for the Bat death AI state. */
#define OV_SELF_0219B12C
#include "psz_ov027.h"

char *EnemyMakara_BatDeathDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
