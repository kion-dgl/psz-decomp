// FUN_overlay_14__02120764 - readable. matched: src/ov014/FUN_overlay_14__02120764.c
/* Pack a save-file character record into a 60-byte character summary record. */
#define OV_SELF_02120764
#include "psz_ov014.h"

void MainMenu_CharRecPackFromSave(MainMenuCharRecord *dst_rec, const unsigned char *save_rec)
{
    dst_rec->has_character = save_rec[100];
    dst_rec->level = save_rec[86];
    MainMenu_CharRecCopyIdentity(&dst_rec->primary_name, save_rec);
    MainMenu_CharRecCopyAppearance(&dst_rec->class_id, save_rec + 36);
    dst_rec->play_time_sec = OV_U32_AT(save_rec, 104);
    OV_S32_AT(dst_rec, 56) = OV_S32_AT(save_rec, 108);
}
