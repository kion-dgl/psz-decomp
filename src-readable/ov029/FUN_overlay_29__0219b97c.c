// FUN_overlay_29__0219b97c - readable. matched: src/ov029/FUN_overlay_29__0219b97c.c
/* Initialize static fixed-point glide damping and SFX threshold for Finjer. */
#define OV_SELF_0219B97C
#include "psz_ov029.h"

void EnemyArca_InitFinjerGlideParams(void)
{
    Upper4_StaticFxParam_Init(g_EnemyArca_FinjerGlideParams, 0xf85u);
    Upper4_StaticFxParam_Init(&g_EnemyArca_FinjerGlideSfxThresh, 0xa4u);
}
