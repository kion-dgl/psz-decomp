// FUN_overlay_21__0219b6c4 - readable. matched: src/ov021/FUN_overlay_21__0219b6c4.c
/* Construct the base tentacle state with its vtable and owner/controller links. */
#define OV_SELF_0219B6C4
#include "psz_ov021.h"

void *BossOctoDiablo_TentStateBaseCtor(unsigned int *state, unsigned int owner, unsigned int controller)
{
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_TentStateBaseVtable);
    state[1] = owner;
    state[2] = controller;
    return state;
}
