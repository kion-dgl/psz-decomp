// FUN_overlay_4__02129bf0 - readable. matched: src/ov004/FUN_overlay_4__02129bf0.c
/* Zero a 20-byte minimap sprite marker descriptor. */
#define OV_SELF_02129BF0
#include "psz_ov004.h"

void FieldHud_MinimapMarkerClear(char *p)
{
    OV_S16_AT(p, 0x0) = 0;
    OV_S16_AT(p, 0x2) = 0;
    OV_S16_AT(p, 0x4) = 0;
    OV_S32_AT(p, 0xc) = 0;
    OV_S32_AT(p, 0x8) = 0;
    OV_S32_AT(p, 0x10) = 0;
}
