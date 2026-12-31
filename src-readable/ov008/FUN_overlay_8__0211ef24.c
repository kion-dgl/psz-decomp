// FUN_overlay_8__0211ef24 - readable. matched: src/ov008/FUN_overlay_8__0211ef24.c
/* Construct and return the ov008 overlay singleton context. */
#include "psz_ov_boot.h"

void *Ov008_GetSingleton(void)
{
    return Ov008_InitContext(g_Ov008_SingletonBuf);
}
