// FUN_overlay_14__021204ec - readable. matched: src/ov014/FUN_overlay_14__021204ec.c
/* Stage a new character slot ID and copy its 60-byte summary record when selection changes. */
#define OV_SELF_021204EC
#include "psz_ov014.h"

void MainMenu_PreviewStageSlot(MainMenuPreview *preview, int slot_id, const unsigned char *src_record)
{
    if (preview->current_slot == slot_id)
        return;
    preview->staged_slot = slot_id;
    OV_U8_AT(preview, 84) = src_record[0];
    OV_U8_AT(preview, 85) = src_record[1];
    OV_U8_AT(preview, 86) = src_record[2];
    OV_U8_AT(preview, 87) = src_record[3];
    OV_U8_AT(preview, 88) = src_record[4];
    OV_U8_AT(preview, 89) = src_record[5];
    OV_U8_AT(preview, 90) = src_record[6];
    OV_U8_AT(preview, 91) = src_record[7];
    OV_PTR_AT(MainMenuIdentityWords, preview, 92) = OV_PTR_AT(const MainMenuIdentityWords, src_record, 8);
    OV_PTR_AT(MainMenuAppearanceBytes, preview, 128) = OV_PTR_AT(const MainMenuAppearanceBytes, src_record, 44);
    OV_U32_AT(preview, 136) = OV_U32_AT(src_record, 52);
    OV_U32_AT(preview, 140) = OV_U32_AT(src_record, 56);
}
