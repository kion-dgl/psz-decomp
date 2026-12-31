// FUN_overlay_20__0219f558 - readable. matched: src/ov020/FUN_overlay_20__0219f558.c
/* Initialize static fixed-point constants for the stomp/bite attack. */
#define OV_SELF_0219F558
#include "psz_ov020.h"

void BossReyburn_StaticInitStompParams(void)
{
    Upper4_StaticFxParam_Init(g_BossReyburn_StompParam_FD90, 0x7800);
    Upper4_StaticFxParam_Init(g_BossReyburn_StompParam_FD8C, 0xf000);
    Upper4_StaticFxParam_Init(g_BossReyburn_StompParam_FD88, 0x16000);
    Upper4_StaticFxParam_Init(g_BossReyburn_StompParam_FD84, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossReyburn_StompParam_FD80, 0x2c000);
    Upper4_StaticFxParam_Init(g_BossReyburn_StompParam_FD78, 0x533);
}
