// FUN_overlay_11__02122e94 - readable. matched: src/ov011/FUN_overlay_11__02122e94.c
/* Apply the preview player actor's height/scale parameter to the active preview camera. */
#define OV_SELF_02122E94
#include "psz_ov011.h"

void CharCreate_PreviewApplyCameraScale(unsigned int *preview)
{
    CharCreateCameraMgr *cam_mgr = g_CharCreate_CameraMgr;
    if (cam_mgr) {
        unsigned int *player_actor = OV_PTR(unsigned int *, preview[5]);
        if (player_actor) {
            void *camera = cam_mgr->cameras[cam_mgr->active_idx];
            if (camera)
                QuestHud_SetScaledParam(camera, OV_S32(player_actor[55]));
        }
    }
}
