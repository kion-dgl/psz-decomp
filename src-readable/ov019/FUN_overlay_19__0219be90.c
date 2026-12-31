// FUN_overlay_19__0219be90 - readable. matched: src/ov019/FUN_overlay_19__0219be90.c
/* Enter Dark Falz's death state: snap to ground, play death animation 22, disable hitboxes, focus defeat camera, and clear hazards. */
#define OV_SELF_0219BE90
#include "psz_ov019.h"

#ifdef __cplusplus
extern "C" {
void BossDarkFalz_DeathStateEnter(char *state)
{
    char *actor = OV_PTR_AT(char *, state, 4);
    char *cam_mgr;
    BossDarkFalzUnionVec death_pos = OV_PTR_AT(BossDarkFalzUnionVec, actor, 0x38);

    death_pos.y = g_BossDarkFalz_ZeroFx;
    OV_PTR_AT(BossDarkFalzUnionVec, actor, 0x38) = death_pos;
    StageEvent_StartTrack(actor, 0, 22, DF_FX_ONE, 0);
    ColliderList_SetSlotActive(actor, 0, 0);
    ColliderList_SetSlotActive(actor, 1, 0);
    ColliderList_SetSlotActive(actor, 2, 0);
    cam_mgr = g_BossDarkFalz_CameraMgr;
    if (cam_mgr) {
        BossDarkFalzDeathCamCtrl *cam_ctrl = OV_PTR_AT(BossDarkFalzDeathCamCtrl *, cam_mgr, 0x58);
        if (cam_ctrl) {
            unsigned short yaw_angle = OV_U16_AT(actor, 0x44);
            BossDarkFalzUnionVec cam_focus = OV_PTR_AT(BossDarkFalzUnionVec, actor, 0x38);
            cam_ctrl->v22(11);
            cam_ctrl->v23(&cam_focus);
            cam_ctrl->v24(yaw_angle);
        }
    }
    BossDarkFalz_SetOrbsActive(actor, 0);
    OV_S32_AT(actor, 0x184) = 0;
    OV_S32_AT(state, 12) = 0;
}
}
#endif
