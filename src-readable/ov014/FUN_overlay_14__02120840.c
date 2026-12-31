// FUN_overlay_14__02120840 - readable. matched: src/ov014/FUN_overlay_14__02120840.c
/* Construct a character slot card, initializing and zeroing its embedded summary record. */
#define OV_SELF_02120840
#include "psz_ov014.h"

void *MainMenu_SlotCardCtor(MainMenuSlotCard *card)
{
    card->text_box = 0;
    MainMenu_CharRecInitNames(&card->record);
    card->tile_count = 0;
    card->text_drawn = 0;
    AT1_MI_CpuFillFast(0, &card->record, 60);
    return card;
}
