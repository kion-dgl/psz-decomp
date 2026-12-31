// FUN_overlay_14__021209b8 - readable. matched: src/ov014/FUN_overlay_14__021209b8.c
/* Ensure slot card text is rendered and submit its selected/unselected frame sprite to sub-HUD. */
#define OV_SELF_021209B8
#include "psz_ov014.h"

void MainMenu_SlotCardRender(MainMenuSlotCard *card, int selected)
{
    MainMenuSpriteDrawSigned frame_spr;
    void *hud_mgr;

    MainMenu_SlotCardDrawText(card);
    hud_mgr = SubHudMgr_GetOrCreate();
    frame_spr.glyph = 0;
    frame_spr.attr = 0;
    frame_spr.prio = 0;
    frame_spr.glyph = 0;
    frame_spr.attr = 0;
    frame_spr.prio = 0;
    frame_spr.y = 0;
    frame_spr.x = 0;
    frame_spr.glyph = selected ? 3 : 2;
    frame_spr.x = card->record.card_x << 12;
    frame_spr.y = (card->record.card_y + 192) << 12;
    SubHudSlot_SubmitSprite(hud_mgr, &frame_spr, 2);
}
