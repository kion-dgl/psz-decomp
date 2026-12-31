// FUN_overlay_11__021227d8 - readable. matched: src/ov011/FUN_overlay_11__021227d8.c
/* Update top-screen banner fade/swap transitions and step and render both banner animations. */
#define OV_SELF_021227D8
#include "psz_ov011.h"

void CharCreate_BannerUpdate(CharCreateBanner *banner)
{
    void *draft = &g_CharCreate_Draft;
    void *player;
    int category, frame_idx;

    switch (banner->state) {
    case 0:
        CharCreate_BannerLoadBgAnim(banner);
        CharCreate_BannerLoadClassAnim(banner, draft);
        if (!ScreenFade_IsAnyActive())
            ScreenFade_Start(1, 1, 0);
        banner->state = 3;
        break;
    case 1:
        if (ScreenFade_IsChannelIdle(1)) {
            category = -1;
            frame_idx = 0;
            CharCreate_BannerResolveClassAnim(banner, &category, &frame_idx, draft);
            if (banner->cur_category != category) {
                ScreenFade_Start(1, 0, 0);
                banner->state = 2;
            } else if (banner->cur_frame != frame_idx)
                CharCreate_BannerSetClassFrame(banner, frame_idx);
        }
        break;
    case 2:
        if (ScreenFade_IsChannelIdle(1)) {
            CharCreate_BannerLoadClassAnim(banner, draft);
            ScreenFade_Start(1, 1, 0);
            banner->state = 3;
        }
        break;
    case 3:
        if (ScreenFade_IsChannelIdle(1))
            banner->state = 1;
        break;
    case 4:
        break;
    }
    player = CharCreate_AnimGetSlot(OV_U32(banner->class_anim_slot));
    if (player) {
        CharCreate_AnimStepFrame(player);
        CharCreate_AnimRender(player);
    }
    player = CharCreate_AnimGetSlot(OV_U32(banner->bg_anim_slot));
    if (player) {
        CharCreate_AnimStepFrame(player);
        CharCreate_AnimRender(player);
    }
}
