// FUN_overlay_31__0219a768 - readable. matched: src/ov031/FUN_overlay_31__0219a768.c
/* Destructor for the 5x5 BossMother arena grid; clears the global singleton pointer. */
#define OV_SELF_0219A768
#include "psz_ov031.h"

void *BossMother_GridDtor(void *grid)
{
    g_BossMother_GridInstance = 0;
    return grid;
}
