// FUN_overlay_11__021226c8 - readable. matched: src/ov011/FUN_overlay_11__021226c8.c
/* Load the looping background banner 2D-in-3D animation if not yet allocated. */
#define OV_SELF_021226C8
#include "psz_ov011.h"

void CharCreate_BannerLoadBgAnim(CharCreateBanner *banner)
{
    char *player;
    if (banner->bg_anim_slot == -1) {
        banner->bg_anim_slot = OV_S32(CharCreate_AnimCreate(0, 0,
                                                            g_CharCreate_BannerRaceFrames[15],
                                                            g_CharCreate_BannerRaceFrames[16],
                                                            g_CharCreate_BannerRaceFrames[17], 0));
        player = OV_CPTR(CharCreate_AnimGetSlot(OV_U32(banner->bg_anim_slot)));
        if (player) {
            CharCreate_AnimSetClip(player, 0);
            CharCreate_AnimSetTrack(player, 0, 1);
            OV_S32_AT(player, 0x2ba8) = 100;
        }
    }
}
