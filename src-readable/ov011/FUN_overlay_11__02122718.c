// FUN_overlay_11__02122718 - readable. matched: src/ov011/FUN_overlay_11__02122718.c
/* Replace the foreground race/class banner animation to match the draft's current race and class. */
#define OV_SELF_02122718
#include "psz_ov011.h"

void CharCreate_BannerLoadClassAnim(CharCreateBanner *banner, CharCreateDraft *draft)
{
    int category, frame_idx;
    unsigned int anim_slot = OV_U32(banner->class_anim_slot);
    char *player;

    if (anim_slot != ~0u) {
        CharCreate_AnimDestroy(anim_slot);
        banner->class_anim_slot = -1;
    }
    if (draft->race_class[0] < 0 || draft->race_class[0] >= 3)
        return;
    category = -1;
    frame_idx = 0;
    CharCreate_BannerResolveClassAnim(banner, &category, &frame_idx, draft);
    anim_slot = CharCreate_AnimCreate(0x1000u, 0x400u,
                                      g_CharCreate_BannerAnimTable[category].anim_path,
                                      g_CharCreate_BannerAnimTable[category].tex_path,
                                      g_CharCreate_BannerAnimTable[category].pltt_path, 0);
    banner->class_anim_slot = OV_S32(anim_slot);
    player = OV_CPTR(CharCreate_AnimGetSlot(anim_slot));
    if (player) {
        CharCreate_AnimSetClip(player, frame_idx);
        CharCreate_AnimSetTrack(player, 0, 0);
        OV_U32_AT(player, 0x2ba8) = 0;
        banner->cur_category = category;
        banner->cur_frame = frame_idx;
    }
}
