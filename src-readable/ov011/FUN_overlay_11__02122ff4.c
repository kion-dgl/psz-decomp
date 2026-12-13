// FUN_overlay_11__02122ff4 - readable. matched: src/ov011/FUN_overlay_11__02122ff4.c
/* Build a starter Mag item record matching the draft character's chosen Mag color index. */
#define OV_SELF_02122FF4
#include "psz_ov011.h"

void CharCreate_DraftBuildStarterMag(CharCreateDraft *draft, void *out_item)
{
    unsigned int mag_color = draft->mag_and_pad[0];
    if (mag_color < CHARCREATE_MAG_COLOR_COUNT)
        G8Item_InitBaseParams(out_item, 0, OV_S32(mag_color));
}
