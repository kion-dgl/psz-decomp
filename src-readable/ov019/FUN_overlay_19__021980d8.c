// FUN_overlay_19__021980d8 - readable. matched: src/ov019/FUN_overlay_19__021980d8.c
/* Set an animation flag bit on Dark Falz and trigger a camera shake when bit 10 is set. */
#define OV_SELF_021980D8
#define OV019_CUSTOM_CAMERA_MGR
#include "psz_ov019.h"

#ifdef __cplusplus
extern "C" {
void BossDarkFalz_SetAnimFlagWithCam(unsigned int *actor_words, int flag_bit)
{
    actor_words[53] |= (1U << flag_bit);
    if (flag_bit == 10) {
        BossDarkFalzCamMgr *cam_mgr = g_BossDarkFalz_CameraMgr;
        if (cam_mgr) {
            BossDarkFalzCamSlot *active_cam = cam_mgr->slots[cam_mgr->active_idx];
            if (active_cam)
                active_cam->onCameraShake(DF_FX_ONE, 10);
        }
    }
}
}
#endif
