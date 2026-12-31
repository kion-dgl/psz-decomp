// FUN_overlay_14__02120860 - readable. matched: src/ov014/FUN_overlay_14__02120860.c
/* Destruct a character slot card, deleting its text box and releasing its VRAM tile count. */
#define OV_SELF_02120860
#include "psz_ov014.h"

void *MainMenu_SlotCardDtor(MainMenuSlotCard *card)
{
    MainMenuVirtualObj *box = card->text_box;
    if (box) {
        TextBoxCanvas_ClearSurface(box, 0);
        PaletteFade_Reset(card->text_box);
        box = card->text_box;
        if (box) {
            if (box)
                box->vtable[1](box);
            card->text_box = 0;
        }
    }
    g_MainMenu_SlotCardTileCursor -= card->tile_count;
    return card;
}
