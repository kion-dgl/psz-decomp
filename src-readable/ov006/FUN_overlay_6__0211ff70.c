// FUN_overlay_6__0211ff70 - readable. matched: src/ov006/FUN_overlay_6__0211ff70.c
/* Advance finale stages (16-17), lower the prop and actor during stage 16, and fade both screens. */
#include "psz_ov006.h"

void EndingCredits_UpdateFinale(char *ctrl)
{
    int bright_level, stage_frames, drop_step;
    float frames_fx;
    char *target;
    EndingCreditsVec prop_pos, actor_pos;

    if (OV_U64_AT(ctrl, 56) >= OV_U64_AT(ctrl, 24) && OV_S32_AT(ctrl, 16) == 0) {
        if (OV_S32_AT(ctrl, 68) >= 17) {
            OV_S32_AT(ctrl, 16) = 1;
            ctrl[12] = GX_GetMasterBrightnessReg(OV006_REG_MASTER_BRIGHT_MAIN);
            return;
        }
        OV_S32_AT(ctrl, 68)++;
        OV_U64_AT(ctrl, 24) = OV_U64_AT(ctrl, 56) + OV_S64(g_EndingCredits_StageDurations[OV_S32_AT(ctrl, 68) + 1]);
    }
    if (OV_S32_AT(ctrl, 16) == 1) {
        OV_S8_AT(ctrl, 12) = OV_S8(OV_S8_AT(ctrl, 12) + 1);
        bright_level = OV_S8(OV_S8_AT(ctrl, 12) / 4);
        if (bright_level >= 16) {
            OV_S32_AT(ctrl, 8) = 1;
            return;
        }
        GXx_SetMasterBrightness(OV006_REG_MASTER_BRIGHT_SUB, bright_level);
        GXx_SetMasterBrightness(OV006_REG_MASTER_BRIGHT_MAIN, bright_level);
    }
    if (OV_S32_AT(ctrl, 68) == 16 && OV006_ENDING_PROP_VPTR(ctrl)) {
        stage_frames = g_EndingCredits_StageDurations[OV_S32_AT(ctrl, 68) + 1];
        if (stage_frames > 0)
            frames_fx = 0.5f + OV_FLOAT(OV_INT(OV_UINT(stage_frames) << 12));
        else
            frames_fx = OV_FLOAT(OV_INT(OV_UINT(stage_frames) << 12)) - 0.5f;
        drop_step = AT1_FX_Div(44237, OV_INT(frames_fx));
        target = OV006_ENDING_PROP_CPTR(ctrl);
        prop_pos = OV_PTR_AT(EndingCreditsVec, target, 108);
        prop_pos.y -= drop_step;
        OV_S32_AT(target, 108) = prop_pos.x;
        OV_S32_AT(target, 112) = prop_pos.y;
        OV_S32_AT(target, 116) = prop_pos.z;
        target = OV_PTR_AT(char *, ctrl, 752);
        if (target) {
            actor_pos = OV_PTR_AT(EndingCreditsVec, target, 156);
            stage_frames = AT1_FX_Div(drop_step, 8192);
            G10_ActorSetWorldPos(OV_VPTR_AT(ctrl, 752), actor_pos.x, actor_pos.y - stage_frames, actor_pos.z);
        }
    }
}
