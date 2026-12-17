// FUN_overlay_14__02120d68 - readable. matched: src/ov014/FUN_overlay_14__02120d68.c
/* Copy a 60-byte character summary record into a slot card and rebuild its text canvas. */
#define OV_SELF_02120D68
#include "psz_ov014.h"

void MainMenu_SlotCardSetRecord(MainMenuSlotCard *card, const unsigned char *src_record)
{
    OV_U8_AT(card, 4) = src_record[0];
    OV_U8_AT(card, 5) = src_record[1];
    OV_U8_AT(card, 6) = src_record[2];
    OV_U8_AT(card, 7) = src_record[3];
    OV_U8_AT(card, 8) = src_record[4];
    OV_U8_AT(card, 9) = src_record[5];
    OV_U8_AT(card, 10) = src_record[6];
    OV_U8_AT(card, 11) = src_record[7];
    OV_PTR_AT(MainMenuIdentityWords, card, 12) = OV_PTR_AT(const MainMenuIdentityWords, src_record, 8);
    OV_PTR_AT(MainMenuAppearanceBytes, card, 48) = OV_PTR_AT(const MainMenuAppearanceBytes, src_record, 44);
    OV_U32_AT(card, 56) = OV_U32_AT(src_record, 52);
    OV_U32_AT(card, 60) = OV_U32_AT(src_record, 56);
    MainMenu_SlotCardRebuildCanvas(card);
}
