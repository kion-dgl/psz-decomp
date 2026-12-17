// FUN_overlay_31__021981ac - readable. matched: src/ov031/FUN_overlay_31__021981ac.c
/* Deleting destructor for the Mother Core flinch AI state. */
#define OV_SELF_021981AC
#include "psz_ov031.h"

char *BossMother_CoreFlinchDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
