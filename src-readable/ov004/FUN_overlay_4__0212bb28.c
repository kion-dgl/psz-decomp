// FUN_overlay_4__0212bb28 - readable. matched: src/ov004/FUN_overlay_4__0212bb28.c
/* Choose the menu transition ID for the upper touch shortcut button. */
#define OV_SELF_0212BB28
#include "psz_ov004.h"

int FieldHud_TouchBarGetUpperMenuId(void *unused_bar)
{
    if (GameConfig_IsWifiEnabled(g_FieldHud_LinkConfig) && GameConfig_GetLinkState(g_FieldHud_LinkConfig) == 1)
        return 3;
    return 0;
}
