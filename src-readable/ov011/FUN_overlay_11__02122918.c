// FUN_overlay_11__02122918 - readable. matched: src/ov011/FUN_overlay_11__02122918.c
/* Return the 3D character preview stage singleton pointer (alternate entry). */
#define OV_SELF_02122918
#include "psz_ov011.h"

void *CharCreate_PreviewGetInstanceAlt(void)
{
    return g_CharCreate_PreviewSlot;
}
