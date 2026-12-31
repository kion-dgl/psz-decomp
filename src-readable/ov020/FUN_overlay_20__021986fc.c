// FUN_overlay_20__021986fc - readable. matched: src/ov020/FUN_overlay_20__021986fc.c
/* Reset flight controller path, velocity, acceleration, and banking parameters. */
#define OV_SELF_021986FC
#include "psz_ov020.h"

void BossReyburn_FlightCtrlReset(unsigned int *flight_words)
{
    flight_words[0] = 0;
    flight_words[1] = 0;
    flight_words[2] = g_BossReyburn_ZeroFx;
    *OV020_PTR_VEC3(flight_words + 3) = g_BossReyburn_ZeroVec3;
    *OV020_PTR_VEC3(flight_words + 6) = g_BossReyburn_ZeroVec3;
    flight_words[9] = OV020_VOL_U32_AT(g_BossReyburn_FlightParams, 15);
    flight_words[10] = OV020_VOL_U32_AT(g_BossReyburn_FlightParams, 15);
    flight_words[11] = OV020_VOL_U32_AT(g_BossReyburn_FlightParams, 16);
    flight_words[12] = OV020_VOL_U32_AT(g_BossReyburn_FlightParams, 14);
    *OV020_PTR_VEC3(flight_words + 13) = g_BossReyburn_ZeroVec3;
    *OV020_PTR_VEC3(flight_words + 16) = g_BossReyburn_ZeroVec3;
    OV_U16_AT(flight_words, 76) = 0;
    flight_words[20] = g_BossReyburn_ZeroFx;
    flight_words[21] = g_BossReyburn_ZeroFx;
    flight_words[22] = g_BossReyburn_ZeroFx;
    flight_words[23] = g_BossReyburn_ZeroFx;
    flight_words[24] = g_BossReyburn_ZeroFx;
    flight_words[25] = g_BossReyburn_ZeroFx;
    flight_words[26] = OV020_VOL_U32_AT(g_BossReyburn_FlightParams, 3);
    flight_words[27] = OV020_VOL_U32_AT(g_BossReyburn_FlightParams, 2);
    OV_U16_AT(flight_words, 112) = 0;
    OV_U16_AT(flight_words, 114) = 0;
}
