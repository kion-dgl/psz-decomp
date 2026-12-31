// FUN_overlay_4__0212bb4c - readable. matched: src/ov004/FUN_overlay_4__0212bb4c.c
/* Choose the lower touch shortcut icon glyph from NPC recruit and chat status. */
#define OV_SELF_0212BB4C
#include "psz_ov004.h"

int FieldHud_TouchBarGetLowerGlyph(void *unused_bar)
{
    if (G8NetMode_CanRecruitNpc(g_FieldHud_LinkConfig) && FieldChatMgr_CountPending(G10_AiMgrGetInstance()) > 0)
        return 30;
    return 29;
}
