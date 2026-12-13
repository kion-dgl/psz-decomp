// FUN_overlay_20__0219df38 - readable. matched: src/ov020/FUN_overlay_20__0219df38.c
/* Reset the meteor controller's position, heading, timers, and active flags. */
#define OV_SELF_0219DF38
#include "psz_ov020.h"

void BossReyburn_MeteorCtrlReset(unsigned int *meteor_words)
{
    *OV020_PTR_VEC3(meteor_words) = g_BossReyburn_ZeroVec3;
    OV_U16_AT(meteor_words, 12) = 0;
    meteor_words[4] = ~0U;
    meteor_words[5] = g_BossReyburn_ZeroFx;
    meteor_words[6] = g_BossReyburn_ZeroFx;
    meteor_words[7] = 0;
    meteor_words[8] = 0;
    meteor_words[9] = g_BossReyburn_ZeroFx;
    meteor_words[10] = 0;
    meteor_words[11] = g_BossReyburn_ZeroFx;
    OV_U16_AT(meteor_words, 48) = 0;
}
