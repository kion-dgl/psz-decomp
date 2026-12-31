// FUN_overlay_14__02120908 - readable. matched: src/ov014/FUN_overlay_14__02120908.c
/* Recreate the slot card's sub-screen text box and allocate its VRAM tile span. */
#define OV_SELF_02120908
#include "psz_ov014.h"

void MainMenu_SlotCardRebuildCanvas(MainMenuSlotCard *card)
{
    MainMenuCanvasDesc canvas_desc;
    int pos_x;
    int pos_y;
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
    box = OV_PTR(MainMenuVirtualObj *, psz_new(60));
    if (box)
        box = OV_PTR(MainMenuVirtualObj *, PaletteFade_Ctor(box));
    card->text_box = box;
    PaletteFade_UploadBlackPltt(box, 1);

    pos_x = card->record.card_x - 104;
    pos_y = card->record.card_y - 4;
    canvas_desc = g_MainMenu_SlotCardCanvasDesc;
    canvas_desc.words[3] = OV_U32(pos_x);
    canvas_desc.words[4] = OV_U32(pos_y);
    canvas_desc.words[0] = g_MainMenu_SlotCardTileCursor + 1u;
    card->tile_count = OV_U32(TextBox_CalcTileSpan(card->text_box, 210, pos_x));
    card->tile_count *= OV_U32(TextBox_CalcTileSpan(card->text_box, 10, pos_y));
    g_MainMenu_SlotCardTileCursor += card->tile_count;
    TextCanvas_InitFromDesc(card->text_box, &canvas_desc);
    TextBoxCanvas_ClearSurface(card->text_box, 0);
}
