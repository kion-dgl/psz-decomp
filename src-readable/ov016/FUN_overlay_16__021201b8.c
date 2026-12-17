// FUN_overlay_16__021201b8 - readable. matched: src/ov016/FUN_overlay_16__021201b8.c
/* Advance the timed credits track, handling A-button skip, fade transitions, and script page draws. */
#define OV_SELF_021201B8
#define OV16_THUMB_CALLS_ARM
#include "psz_ov016.h"

void MovieCredits_Update(char *credits)
{
    ov_u64 now_ms, elapsed_ms;
    int page_delay_ms;
    if (Pad_IsRepeatPressed(1) == 1) {
        QuestTransition_Commit(1);
        return;
    }
    if (OV_U32_AT(credits, 0))
        return;
    now_ms = (OS_GetTick() << 6) / 33514;
    OV_U64_AT(credits, 12) += (FaApp_GetTotalTicks() << 6) / 33514;
    elapsed_ms = now_ms - OV_U64_AT(credits, 12);
    if (!ScreenFade_IsChannelIdle(2))
        return;
    if (elapsed_ms < OV_U64_AT(credits, 20))
        return;
    if (OV_U32_AT(credits, 8) != 2) {
        OV_U32_AT(credits, 8) = 2;
        ScreenFade_Start(2, 2, 1);
        return;
    }
    TextBoxCanvas_ClearSurface(OV_VPTR_AT(credits, 4), 0);
    page_delay_ms = MovieCreditsScript_Step(credits + 32, OV_VPTR_AT(credits, 4));
    OV_U64_AT(credits, 20) = elapsed_ms + OV_U64(OV_S64(page_delay_ms));
    if (page_delay_ms == -1) {
        OV_U32_AT(credits, 0) = 1;
        return;
    }
    OV_U32_AT(credits, 8) = 1;
    ScreenFade_Start(2, 1, 1);
}
