// FUN_overlay_20__0219bc7c - readable. matched: src/ov020/FUN_overlay_20__0219bc7c.c
/* Reset a single fireball projectile slot's handles, kinematics, and state fields. */
#define OV_SELF_0219BC7C
#include "psz_ov020.h"

void BossReyburn_FireballSlotReset(unsigned int *slot_words)
{
    slot_words[0] = OV020_U32_RAW(g_BossReyburn_InvalidHandleBRaw);
    slot_words[1] = OV020_U32_RAW(g_BossReyburn_InvalidHandleARaw);
    slot_words[15] = 0;
    slot_words[16] = 0;
    *OV020_PTR_VEC3(slot_words + 3) = *OV020_PTR_VEC3(g_BossReyburn_ZeroVec3Raw);
    *OV020_PTR_VEC3(slot_words + 6) = *OV020_PTR_VEC3(g_BossReyburn_ZeroVec3Raw);
    OV_U16_AT(slot_words, 36) = 0;
    OV_U16_AT(slot_words, 48) = 0;
    slot_words[10] = OV020_U32_RAW(g_BossReyburn_ZeroFxRaw);
    slot_words[14] = 0;
    slot_words[17] = 4096;
    slot_words[11] = ~0U;
    slot_words[13] = 1;
}
