// FUN_overlay_4__0212e638 - readable. matched: src/ov004/FUN_overlay_4__0212e638.c
/* Construct the overlay's static palette fade helper and register its atexit hook. */
#define OV_SELF_0212E638
#include "psz_ov004.h"

void FieldHud_StaticInit(void)
{
    PaletteFade_Ctor(OV_VPTR(g_FieldHud_StaticPaletteFade));
    crt_register_atexit(OV_VPTR(g_FieldHud_StaticPaletteFade), OV_VPTR(g_FieldHud_PaletteFadeNullThumb), OV_VPTR(g_FieldHud_StaticAtExitNode));
}
