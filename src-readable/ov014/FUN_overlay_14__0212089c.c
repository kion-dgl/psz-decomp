// FUN_overlay_14__0212089c - readable. matched: src/ov014/FUN_overlay_14__0212089c.c
/* Lazily draw the slot card's character name (or empty label) and class string onto its text box. */
#define OV_SELF_0212089C
#include "psz_ov014.h"

void MainMenu_SlotCardDrawText(MainMenuSlotCard *card)
{
    if (!card->text_drawn) {
        if (card->record.has_character)
            TextLayer_DispatchStr(card->text_box, &card->record.primary_name, 0, 0, 2);
        else
            TextLayer_DrawControlStr(card->text_box, MsgTableMgr_LookupEntry(0, 1, 0), 0, 0, 2);
        if (card->record.has_character)
            TextLayer_DrawControlStr(card->text_box, MsgTableMgr_LookupEntry(1, 1, card->record.class_id), 70, 0, 2);
        card->text_drawn = 1;
    }
}
