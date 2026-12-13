// FUN_overlay_11__021229b4 - readable. matched: src/ov011/FUN_overlay_11__021229b4.c
/* Restore the 3D preview stage camera and background from the name-entry preset to full-body view. */
#define OV_SELF_021229B4
#include "psz_ov011.h"

void CharCreate_PreviewExitNameCamera(unsigned char *preview)
{
    CharCreateCameraMgr *cam_mgr = g_CharCreate_CameraMgr;
    if (cam_mgr) {
        void *camera = cam_mgr->cameras[cam_mgr->active_idx];
        if (camera)
            QuestCamCtrl_ResetPresets(camera);
    }
    if (OV_S32_AT(preview, 52)) {
        CharCreate_PreviewSetupBg(preview, 0);
        OV_S32_AT(preview, 52) = 0;
    }
}
