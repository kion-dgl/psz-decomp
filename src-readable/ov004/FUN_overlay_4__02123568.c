// FUN_overlay_4__02123568 - readable. matched: src/ov004/FUN_overlay_4__02123568.c
/* Dispatch the active equip menu state handler and draw the persistent header icon. */
#define OV_SELF_02123568
#include "psz_ov004.h"

#ifdef __cplusplus
extern "C" {
#endif

void FieldHud_EquipMenuTick(FieldHudEquipScope *menu)
{
    FieldHudDraw sprite;
    char *actor = g_FieldHud_LocalPlayerRef;

    if (actor) {
        OV_U32_AT(actor, 592) |= 1;
        LocalPlayer_ResetIdleIfActive(actor);
    }
    if (G2dResMgr_IsSlotReady(G2dResMgr_GetInstance(), menu->words[0])) {
        if (Pad_IsRepeatPressed(8))
            FieldHud_EquipMenuCloseOnce(menu);
        if (g_FieldHud_EquipStateHandlers[menu->state])
            (menu->*g_FieldHud_EquipStateHandlers[menu->state])();
        FieldHud_EquipMenuDrawSubHeader(menu);
        if (menu->state > 1)
            ItemDescPanel_Render(ItemInfoWin_GetInstance(), 0);
        vec16_zero(&sprite);
        sprite.h[0] = 39;
        sprite.xy[0] = 0x49000;
        sprite.xy[1] = 0x16b000;
        SubHudSprite_Submit(&sprite, G9UiTexMgr_GetIconCtx(G8PopupFont_GetBank()));
    }
}

#ifdef __cplusplus
}
#endif
