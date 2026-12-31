// FUN_overlay_31__021986f4 - readable. matched: src/ov031/FUN_overlay_31__021986f4.c
/* Deleting destructor for the Blade attack AI state. */
#define OV_SELF_021986F4
#include "psz_ov031.h"

char *BossMother_BladeAttackDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
