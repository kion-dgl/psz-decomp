// FUN_overlay_12__021378d8 - readable. matched: src/ov012/FUN_overlay_12__021378d8.c
/* Handle root menu and sub-menu cursor navigation, confirm, and cancel transitions. */
#define OV_SELF_021378D8
#include "psz_ov012_c.h"

int CityFacC_AltShop_PollMenuInput(int *ctx)
{
    switch (ctx[7]) {
    case 0:
        if (Pad_IsRepeatPressed(1)) {
            if (ctx[5] == 0) {
                StageAudio_PlayCue(0, 0, 0, 0, -1);
                ctx[7] = 1;
                if (ctx[6] != -1) ctx[5] = ctx[6];
                else ctx[5] = 0;
                ctx[4] = 1;
            } else if (!ScreenFade_IsAnyActive()) {
                StageAudio_PlayCue(0, 0, 0, 0, -1);
                return 1;
            }
        } else if (Pad_IsHeld(64) || Pad_IsHeld(128)) {
            ctx[5] ^= 1;
            StageAudio_PlayCue(0, 2, 0, 0, -1);
        }
        break;
    case 1:
        if (Pad_IsRepeatPressed(1)) {
            if (!ScreenFade_IsAnyActive()) {
                StageAudio_PlayCue(0, 0, 0, 0, -1);
                ctx[6] = ctx[5];
                return 1;
            }
        } else if (Pad_IsRepeatPressed(2)) {
            StageAudio_PlayCue(0, 1, 0, 0, -1);
            ctx[7] = 0;
            ctx[5] = 0;
            ctx[4] = 1;
        } else if (Pad_IsHeld(64)) {
            if (ctx[5] <= 0) ctx[5] = 2;
            else ctx[5]--;
            StageAudio_PlayCue(0, 2, 0, 0, -1);
        } else if (Pad_IsHeld(128)) {
            if (ctx[5] >= 2) ctx[5] = 0;
            else ctx[5]++;
            StageAudio_PlayCue(0, 2, 0, 0, -1);
        }
        break;
    }
    return 0;
}
