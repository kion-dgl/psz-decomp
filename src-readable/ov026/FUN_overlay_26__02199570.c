// FUN_overlay_26__02199570 - readable. matched: src/ov026/FUN_overlay_26__02199570.c
/* Deleting destructor for the Reyhound flinch AI state. */
#define OV_SELF_02199570
#include "psz_ov026.h"

void *EnemyRioh_ReyhoundFlinchDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
