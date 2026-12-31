// FUN_overlay_30__0219ac58 - readable. matched: src/ov030/FUN_overlay_30__0219ac58.c
/* Initialize Phobos spawn state wait duration constant (0x25800). */
#define OV_SELF_0219AC58
#include "psz_ov030.h"

void EnemyShrine_InitPhobosSpawnWait(void)
{
    OV030_CALL_STATIC_FX_INIT(g_EnemyShrine_PhobosSpawnWaitDur, 0x00025800u);
}
