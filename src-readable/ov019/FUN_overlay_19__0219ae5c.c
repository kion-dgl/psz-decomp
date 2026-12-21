// FUN_overlay_19__0219ae5c - readable. matched: src/ov019/FUN_overlay_19__0219ae5c.c
/* Construct Dark Falz's pursue AI state handler. */
#define OV_SELF_0219AE5C
#include "psz_ov019.h"

void *BossDarkFalz_PursueStateCtor(unsigned int *state)
{
    BossDarkFalz_StateBaseCtor(state);
    state[0] = OV_U32(g_BossDarkFalz_PursueStateVtable);
    return state;
}
