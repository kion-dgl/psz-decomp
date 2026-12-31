// FUN_overlay_12__02135094 - readable. matched: src/ov012/FUN_overlay_12__02135094.c
/* Draw a shop footer prompt string at the bottom of the text canvas. */
#define OV_SELF_02135094
#include "psz_ov012_c.h"

void CityFacC_ShopUi_DrawFooterText(const char *text)
{
    CityFacC_TextCanvas_DrawControlStr(text,18,177,2);
}
