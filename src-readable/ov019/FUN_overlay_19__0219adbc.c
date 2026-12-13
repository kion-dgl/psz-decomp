// FUN_overlay_19__0219adbc - readable. matched: src/ov019/FUN_overlay_19__0219adbc.c
/* Construct Dark Falz's null/placeholder AI state handler. */
#define OV_SELF_0219ADBC
#include "psz_ov019.h"

void *BossDarkFalz_NullStateCtor(unsigned int *state)
{
    BossDarkFalz_StateBaseCtor(state);
    state[0] = OV_U32(g_BossDarkFalz_NullStateVtable);
    return state;
}
