// FUN_overlay_24__0219bfe8 - readable. matched: src/ov024/FUN_overlay_24__0219bfe8.c
/* Initialize the static Snake approach speed and stop-range parameters. */
#define OV_SELF_0219BFE8
#include "psz_ov024.h"

void EnemyGurhacia_InitSnakeApproachParams(void)
{
    Upper4_StaticFxParam_Init(&g_EnemyGurhacia_SnakeApproachSpeed, 0x11fu);
    Upper4_StaticFxParam_Init(&g_EnemyGurhacia_SnakeApproachStopRange, 0x4800u);
}
