// FUN_overlay_12__021350a4 - readable. matched: src/ov012/FUN_overlay_12__021350a4.c
/* Draw a narrow-font string horizontally centered around an offset from a base position. */
#define OV_SELF_021350A4
#include "psz_ov012_c.h"

void CityFacC_ShopUi_DrawCenteredText(const void *text, int offset, const int *position)
{
    unsigned int width = PSZ_StrNLen(text, 255);
    int cur_dx = offset - (int)((width * 5) >> 1);
    CityFacC_TextCanvas_DrawControlStr(text, position[0] + cur_dx, position[1], 2);
}
