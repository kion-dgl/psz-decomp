// FUN_overlay_19__0219ad80 - readable. matched: src/ov019/FUN_overlay_19__0219ad80.c
/* Construct Dark Falz's spawn/intro AI state handler. */
#define OV_SELF_0219AD80
#include "psz_ov019.h"

void *BossDarkFalz_SpawnStateCtor(unsigned int *state)
{
    BossDarkFalz_StateBaseCtor(state);
    state[0] = OV_U32(g_BossDarkFalz_SpawnStateVtable);
    return state;
}
