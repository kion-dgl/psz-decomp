// FUN_overlay_31__02197fd0 - readable. matched: src/ov031/FUN_overlay_31__02197fd0.c
/* Deleting destructor for the Mother Core cast AI state. */
#define OV_SELF_02197FD0
#include "psz_ov031.h"

char *BossMother_CoreCastDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
