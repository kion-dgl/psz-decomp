// FUN_overlay_12__02134a20 - readable. matched: src/ov012/FUN_overlay_12__02134a20.c
/* Clear BG3 VRAM and destroy the 2D shop background layer. */
#define OV_SELF_02134A20
#include "psz_ov012_c.h"

char *CityFacC_ShopBg_Dtor(char *self)
{
    CityFacC_ShopBg_ClearMainBg3(self);
    UiV6_TouchMenuBaseDtor(self);
    return self;
}
