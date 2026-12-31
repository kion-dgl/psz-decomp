// FUN_overlay_20__0219e64c - readable. matched: src/ov020/FUN_overlay_20__0219e64c.c
/* Reset the shockwave controller's handles, origin vector, heading, and phase. */
#define OV_SELF_0219E64C
#include "psz_ov020.h"

void BossReyburn_ShockwaveCtrlReset(unsigned int *wave_words)
{
    wave_words[0] = OV020_U32_RAW(g_BossReyburn_InvalidHandleBRaw);
    wave_words[1] = OV020_U32_RAW(g_BossReyburn_InvalidHandleARaw);
    wave_words[2] = OV020_U32_RAW(g_BossReyburn_ZeroFxRaw);
    *OV020_PTR_VEC3(wave_words + 3) = OV020_VEC3_ZERO_RAW;
    OV_U16_AT(wave_words, 24) = 0;
    wave_words[7] = ~0U;
}
