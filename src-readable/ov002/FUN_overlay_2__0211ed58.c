// FUN_overlay_2__0211ed58 - readable. matched: src/ov002/FUN_overlay_2__0211ed58.c
/* Construct and return the ov002 overlay singleton context. */
#include "psz_ov_boot.h"

void *Ov002_GetSingleton(void)
{
    return Ov002_InitContext(g_Ov002_SingletonBuf);
}
