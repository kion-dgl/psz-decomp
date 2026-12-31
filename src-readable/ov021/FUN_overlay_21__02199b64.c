// FUN_overlay_21__02199b64 - readable. matched: src/ov021/FUN_overlay_21__02199b64.c
/* Construct Boss AI State 13 (Tentacle Command) with its virtual dispatch table. */
#define OV_SELF_02199B64
#include "psz_ov021.h"

void *BossOctoDiablo_State13TentacleCmdCtor(unsigned int *state)
{
    BossOctoDiablo_StateBaseCtor(state);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_State13TentacleCmdVtable);
    return state;
}
