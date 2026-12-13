// FUN_overlay_11__021227b4 - readable. matched: src/ov011/FUN_overlay_11__021227b4.c
/* Switch the active class banner clip index within the currently loaded animation bank. */
#define OV_SELF_021227B4
#include "psz_ov011.h"

void CharCreate_BannerSetClassFrame(CharCreateBanner *banner, int clip_idx)
{
    void *player = CharCreate_AnimGetSlot(OV_U32(banner->class_anim_slot));
    if (player) {
        CharCreate_AnimSetClip(player, clip_idx);
        banner->cur_frame = clip_idx;
    }
}
