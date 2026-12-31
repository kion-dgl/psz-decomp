// FUN_overlay_30__0219ac6c - readable. matched: src/ov030/FUN_overlay_30__0219ac6c.c
/* Initialize Phobos close-bash state wait duration constant (0x34800). */
#define OV_SELF_0219AC6C
#include "psz_ov030.h"

void EnemyShrine_InitPhobosBashWait(void)
{
    OV030_CALL_STATIC_FX_INIT(g_EnemyShrine_PhobosBashWaitDur, 0x00034800u);
}
