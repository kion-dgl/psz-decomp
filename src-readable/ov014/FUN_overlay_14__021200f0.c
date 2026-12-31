// FUN_overlay_14__021200f0 - readable. matched: src/ov014/FUN_overlay_14__021200f0.c
/* Initialize both embedded 16-byte tagged-name fields inside a character summary record. */
#define OV_SELF_021200F0
#include "psz_ov014.h"

void *MainMenu_CharRecInitNames(MainMenuCharRecord *record)
{
    PSZ_Str16_Init(&record->primary_name);
    PSZ_Str16_Init(&record->secondary_name);
    return record;
}
