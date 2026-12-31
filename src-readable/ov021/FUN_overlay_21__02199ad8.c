// FUN_overlay_21__02199ad8 - readable. matched: src/ov021/FUN_overlay_21__02199ad8.c
/* Construct Boss AI State 06 (Ink Barrage) with its virtual dispatch table. */
#define OV_SELF_02199AD8
#include "psz_ov021.h"

void *BossOctoDiablo_State06InkBarrageCtor(unsigned int *state)
{
    BossOctoDiablo_StateBaseCtor(state);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_State06InkBarrageVtable);
    return state;
}
