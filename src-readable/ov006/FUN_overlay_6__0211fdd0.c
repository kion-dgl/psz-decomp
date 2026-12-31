// FUN_overlay_6__0211fdd0 - readable. matched: src/ov006/FUN_overlay_6__0211fdd0.c
/* Advance the 15-stage ending slideshow, updating BG screens, actor poses, overlays, and fades. */
#include "psz_ov006.h"

void EndingCredits_UpdateSlideshow(char *ctrl)
{
    int fade_state = OV_S32_AT(ctrl, 748), stage_idx;
    char *node;

    if (fade_state == 0 && OV_U64_AT(ctrl, 56) >= OV_U64_AT(ctrl, 24)) {
        const int *pose_cfg;

        OV_S32_AT(ctrl, 68)++;
        OV_U64_AT(ctrl, 24) = OV_U64_AT(ctrl, 56) + OV_S64(g_EndingCredits_StageDurations[OV_S32_AT(ctrl, 68) + 1]);
        stage_idx = OV_S32_AT(ctrl, 68);
        if (stage_idx < OV006_BG_REC_COUNT) {
            EndingCreditsBgView *view = OV_PTR(EndingCreditsBgView *, ctrl);

            NNS_G2dBGSetup(3, view->bg_recs[stage_idx].words[5], view->bg_recs[stage_idx].words[4],
                           view->bg_recs[stage_idx].words[3], view->bg_recs[stage_idx].words[6],
                           view->bg_recs[stage_idx].words[7], 0, 1);
        }
        pose_cfg = 0;
        stage_idx = OV_S32_AT(ctrl, 68);
        if (stage_idx >= 1 && stage_idx < OV006_BG_REC_COUNT) {
            EndingCredits_SetVisibility(ctrl, 1, 1, 1);
            pose_cfg = OV_PTR(const int *, OV_PTR(char **, g_EndingCredits_PoseTableByClass[OV_S8_AT(ctrl, 805)])[OV_U8_AT(ctrl, 889)]);
            pose_cfg = OV_PTR(const int *, OV_PTR(const char *, pose_cfg) + 24 * (OV_S32_AT(ctrl, 68) - 1));
        } else if (stage_idx == OV006_BG_REC_COUNT) {
            pose_cfg = OV_PTR(const int *, g_EndingCredits_FinalePoseTable + 24 * OV_S8_AT(ctrl, 805));
            EndingCredits_SetVisibility(ctrl, 0, 0, 0);
            OV_S32_AT(ctrl, 752) = OV_S32_AT(ctrl, 760);
            EndingCredits_SetVisibility(ctrl, 1, 0, 0);
            node = OV_PTR_AT(char *, ctrl, 4400);
            if (node)
                OV_U32_AT(node, 24) |= 1;
        } else
            EndingCredits_SetVisibility(ctrl, 0, 0, 0);
        if (pose_cfg)
            EndingCredits_ApplyActorPose(ctrl, pose_cfg);
        node = OV_PTR_AT(char *, ctrl, 4384);
        if (node) {
            if (g_EndingCredits_StageOverlayFlags[OV_S32_AT(ctrl, 68) + 1] == 1)
                OV_U32_AT(node, 24) |= 1;
            else
                OV_U32_AT(node, 24) &= ~1U;
        }
        OV_S32_AT(ctrl, 748) = 2;
    } else if (fade_state == 2) {
        OV_S32_AT(ctrl, 748) = 1;
        ScreenFade_Start(1, 1, 1);
        if (OV_S32_AT(ctrl, 68) == OV006_BG_REC_COUNT)
            OV_PTR_AT(EndingCreditsPair, ctrl, 0) = *OV_PTR(EndingCreditsPair *, g_EndingCredits_StateHandlerTable + 4);
    } else if (OV_U64_AT(ctrl, 56) >= OV_U64_AT(ctrl, 24)) {
        OV_S32_AT(ctrl, 748) = 0;
        ScreenFade_Start(1, 2, 1);
    }
}
