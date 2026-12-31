// FUN_overlay_18__021226ec - readable. matched: src/ov018/FUN_overlay_18__021226ec.c
/* Step the backdrop fade/swap state machine and advance/render both 2D animation layers. */
#define OV_SELF_021226EC
#include "psz_ov018.h"

void WirelessMenu_BackdropUpdate(char *backdrop)
{
    void *profile = &g_WirelessMenu_DraftProfile;
    void *anim;
    int category, scene_idx;
    switch (OV_U32_AT(backdrop, 8)) {
    case 0:
        WirelessMenu_BackdropLoadBgAnim(backdrop);
        WirelessMenu_BackdropLoadPortrait(backdrop, profile);
        if (!ScreenFade_IsAnyActive())
            ScreenFade_Start(1, 1, 0);
        OV_U32_AT(backdrop, 8) = 3;
        break;
    case 1:
        if (ScreenFade_IsChannelIdle(1)) {
            category = -1;
            scene_idx = 0;
            WirelessMenu_BackdropResolveClass(backdrop, &category, &scene_idx, profile);
            if (OV_S32_AT(backdrop, 20) != category) {
                ScreenFade_Start(1, 0, 0);
                OV_U32_AT(backdrop, 8) = 2;
            } else if (OV_S32_AT(backdrop, 24) != scene_idx)
                WirelessMenu_BackdropSetPortraitFrm(backdrop, scene_idx);
        }
        break;
    case 2:
        if (ScreenFade_IsChannelIdle(1)) {
            WirelessMenu_BackdropLoadPortrait(backdrop, profile);
            ScreenFade_Start(1, 1, 0);
            OV_U32_AT(backdrop, 8) = 3;
        }
        break;
    case 3:
        if (ScreenFade_IsChannelIdle(1))
            OV_U32_AT(backdrop, 8) = 1;
        break;
    case 4:
        break;
    }
    anim = WirelessMenu_AnimGet(OV_U32_AT(backdrop, 16));
    if (anim) {
        WirelessMenu_AnimAdvanceFrame(anim);
        WirelessMenu_AnimRender(anim);
    }
    anim = WirelessMenu_AnimGet(OV_U32_AT(backdrop, 12));
    if (anim) {
        WirelessMenu_AnimAdvanceFrame(anim);
        WirelessMenu_AnimRender(anim);
    }
}
