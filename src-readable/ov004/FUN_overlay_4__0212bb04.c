// FUN_overlay_4__0212bb04 - readable. matched: src/ov004/FUN_overlay_4__0212bb04.c
/* Choose the upper touch shortcut icon glyph from link state and Wi-Fi mode. */
#define OV_SELF_0212BB04
#include "psz_ov004.h"

int FieldHud_TouchBarGetUpperGlyph(void *unused_bar)
{
    if (GameConfig_IsWifiEnabled(g_FieldHud_LinkConfig) && GameConfig_GetLinkState(g_FieldHud_LinkConfig) == 1)
        return 31;
    return 28;
}
