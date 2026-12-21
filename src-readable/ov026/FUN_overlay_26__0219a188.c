// FUN_overlay_26__0219a188 - readable. matched: src/ov026/FUN_overlay_26__0219a188.c
/* Deleting destructor for the Reyhound wait AI state. */
#define OV_SELF_0219A188
#include "psz_ov026.h"

void *EnemyRioh_ReyhoundWaitDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
