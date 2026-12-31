// FUN_overlay_4__02129ed4 - readable. matched: src/ov004/FUN_overlay_4__02129ed4.c
/* Return the active minimap singleton pointer. */
#define OV_SELF_02129ED4
#include "psz_ov004.h"

int FieldHud_MinimapGetInstance(void)
{
    return g_FieldHud_MinimapState[0];
}
