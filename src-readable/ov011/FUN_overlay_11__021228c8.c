// FUN_overlay_11__021228c8 - readable. matched: src/ov011/FUN_overlay_11__021228c8.c
/* Map a draft character's race and class IDs to the top-screen banner animation category and clip index. */
#define OV_SELF_021228C8
#include "psz_ov011.h"

void CharCreate_BannerResolveClassAnim(void *banner_unused, int *out_category, int *out_clip,
                                       CharCreateDraft *draft)
{
    int race_id = draft->race_class[0];
    if (race_id >= 0 && race_id < 3) {
        if (draft->appearance[0] == 255u) {
            *out_category = 0;
            *out_clip = OV_PTR(const int *, g_CharCreate_BannerRaceFrames)[draft->race_class[0]];
        } else {
            *out_category = race_id + 1;
            *out_clip = FieldHud_SubtractTierBase(draft->appearance[0], draft->race_class[0]);
        }
    }
}
