// FUN_overlay_21__02199f00 - readable. matched: src/ov021/FUN_overlay_21__02199f00.c
/* Tail-dispatch a state value packet through the owning boss actor. */
#define OV_SELF_02199F00
#include "psz_ov021.h"

void BossOctoDiablo_AiDispatchValue(void **ai, int value)
{
    OV021_TAIL_VALUE(g_BossOctoDiablo_SendStateValSym, ai[1], value);
}
