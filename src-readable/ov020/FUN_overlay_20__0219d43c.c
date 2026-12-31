// FUN_overlay_20__0219d43c - readable. matched: src/ov020/FUN_overlay_20__0219d43c.c
/* Reset a single flame pillar hazard slot's handles, position, and timer. */
#define OV_SELF_0219D43C
#include "psz_ov020.h"

void BossReyburn_FlamePillarSlotReset(unsigned int *slot_words)
{
    slot_words[0] = g_BossReyburn_InvalidHandleB;
    slot_words[1] = g_BossReyburn_InvalidHandleA;
    slot_words[2] = g_BossReyburn_ZeroFx;
    *OV020_PTR_VEC3(slot_words + 3) = g_BossReyburn_ZeroVec3;
    slot_words[6] = 0;
}
