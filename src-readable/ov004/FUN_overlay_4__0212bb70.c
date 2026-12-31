// FUN_overlay_4__0212bb70 - readable. matched: src/ov004/FUN_overlay_4__0212bb70.c
/* Choose the menu transition ID for the lower touch shortcut button. */
#define OV_SELF_0212BB70
#include "psz_ov004.h"

int FieldHud_TouchBarGetLowerMenuId(void *unused_bar)
{
    if (G8NetMode_CanRecruitNpc(g_FieldHud_LinkConfig) && FieldChatMgr_CountPending(G10_AiMgrGetInstance()) > 0)
        return 2;
    if (GameConfig_IsWifiEnabled(g_FieldHud_LinkConfig) && GameConfig_GetLinkState(g_FieldHud_LinkConfig) == 1)
        return -1;
    return 1;
}
