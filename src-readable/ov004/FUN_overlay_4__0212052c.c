// FUN_overlay_4__0212052c - readable. matched: src/ov004/FUN_overlay_4__0212052c.c
/* Draw the shared multiplayer or local status badge for the active player. */
#define OV_SELF_0212052C
#include "psz_ov004.h"

void FieldHud_CoreDrawStatusIcon(void)
{
    unsigned char *manager;
    int owner;
    if (G8NetMode_CanRecruitNpc(OV_CVPTR(g_FieldHud_LinkConfig))) {
        G9UiIcon_DrawAt(106, 0x1d000, 0xc8000, G9UiTexMgr_GetGaugeCtx(G8PopupFont_GetBank()));
        return;
    }
    manager=g_FieldHud_LocalPlayerPtr;
    if (manager) {
        owner=OV_S32_AT(manager, 252);
        if (owner==PartyMgr_GetFirstActiveUid(OV_CVPTR(g_FieldHud_LinkConfig)))G9UiIcon_DrawAt(106, 0x1d000, 0xc8000, G9UiTexMgr_GetGaugeCtx(G8PopupFont_GetBank()));
    }
}
