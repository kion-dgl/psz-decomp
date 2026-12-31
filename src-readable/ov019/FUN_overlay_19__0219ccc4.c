// FUN_overlay_19__0219ccc4 - readable. matched: src/ov019/FUN_overlay_19__0219ccc4.c
/* Deleting destructor for Dark Falz's idle/taunt AI state. */
#define OV_SELF_0219CCC4
#include "psz_ov019.h"

char *BossDarkFalz_IdleStateDeletingDtor(char *state)
{
    psz_delete(state);
    return state;
}
