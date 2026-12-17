// FUN_overlay_14__02120810 - readable. matched: src/ov014/FUN_overlay_14__02120810.c
/* Unpack a populated character summary record into a save-record buffer and return 1 if valid. */
#define OV_SELF_02120810
#include "psz_ov014.h"

int MainMenu_CharRecUnpackToSave(const MainMenuCharRecord *src_rec, unsigned char *out_save)
{
    if (src_rec->has_character) {
        MainMenu_CharRecCopyIdentity(out_save, &src_rec->primary_name);
        MainMenu_CharRecCopyAppearance(out_save + 36, &src_rec->class_id);
        out_save[86] = src_rec->level;
        return 1;
    }
    return 0;
}
