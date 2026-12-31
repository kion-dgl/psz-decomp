// FUN_overlay_25__0219aa3c - readable. matched: src/ov025/FUN_overlay_25__0219aa3c.c
/* Initialize the Seal breath effect lateral offset constant via the Thumb static-init veneer. */
#define OV_SELF_0219AA3C
#include "psz_ov025.h"

void EnemyOzette_InitSealFxOffset(void)
{
    OV025_CALL_STATIC_FX_INIT(&g_EnemyOzette_SealFxSideOffset, 0x000005fcu);
}
