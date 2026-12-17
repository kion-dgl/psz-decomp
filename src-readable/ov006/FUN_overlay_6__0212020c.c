// FUN_overlay_6__0212020c - readable. matched: src/ov006/FUN_overlay_6__0212020c.c
/* Apply a 6-int pose config (anim, frame, XYZ position, yaw) to the actor and sync Mag frames. */
#define OV_SELF_0212020C
#include "psz_ov006.h"

void EndingCredits_ApplyActorPose(char *ctrl, const int *pose_cfg)
{
    EndingCreditsVec pos_fx;
    int clip_frames;
    char *mag_holder, *mag_part;
    void *anim_track;

    if (!pose_cfg || !OV_VPTR_AT(ctrl, 752))
        return;
    vec3_set(&pos_fx, pose_cfg[2], pose_cfg[3], pose_cfg[4]);
    PlayerActor_TeleportVec(OV_VPTR_AT(ctrl, 752), &pos_fx);
    Participant_SetState(OV_VPTR_AT(ctrl, 752),
                         OV_U16((OV_S64(pose_cfg[5]) * OV006_DEG_TO_IDX_MUL + OV006_DEG_TO_IDX_ROUND) >> OV006_DEG_TO_IDX_SHIFT));
    OV_S32_AT(ctrl, 872) = pose_cfg[0];
    OV_S32_AT(ctrl, 876) = pose_cfg[1];
    PlayerBase_PlayBankAnim(OV_VPTR_AT(ctrl, 752), OV_S32_AT(ctrl, 872), 0, 0);
    anim_track = EntitySlot_Resolve(OV_VPTR_AT(OV_PTR_AT(char *, ctrl, 752), 140), 0);
    if (anim_track) {
        int cur_clip = AnimTrack_GetClipId(anim_track);
        int want_frame = OV006_VOL_S32_AT(ctrl, 876);

        if (cur_clip != want_frame)
            EntitySlot_SetCounter(anim_track, want_frame);
    }
    mag_holder = OV_PTR_AT(char *, ctrl, 880);
    if (mag_holder) {
        mag_part = OV_PTR_AT(char *, mag_holder, 20);
        if (mag_part && OV_VPTR_AT(mag_part, 48)) {
            anim_track = EntitySlot_Resolve(OV_VPTR_AT(mag_part, 48), 0);
            if (anim_track) {
                clip_frames = AnimTrack_GetClipDurationFx(anim_track);
                if (OV_S32_AT(ctrl, 872) >= 14)
                    AuraFxBase_SetAllAnimFrames(OV_VPTR_AT(OV_PTR_AT(char *, ctrl, 880), 20), clip_frames - 1);
                else
                    AuraFxBase_SetAllAnimFrames(OV_VPTR_AT(OV_PTR_AT(char *, ctrl, 880), 20), 0);
            }
        }
        mag_part = OV_PTR_AT(char *, OV_PTR_AT(char *, ctrl, 880), 24);
        if (mag_part && OV_VPTR_AT(mag_part, 48)) {
            anim_track = EntitySlot_Resolve(OV_VPTR_AT(mag_part, 48), 0);
            if (anim_track) {
                clip_frames = AnimTrack_GetClipDurationFx(anim_track);
                if (OV_S32_AT(ctrl, 872) >= 14)
                    AuraFxBase_SetAllAnimFrames(OV_VPTR_AT(OV_PTR_AT(char *, ctrl, 880), 20), clip_frames - 1);
                else
                    AuraFxBase_SetAllAnimFrames(OV_VPTR_AT(OV_PTR_AT(char *, ctrl, 880), 20), 0);
            }
        }
    }
}
