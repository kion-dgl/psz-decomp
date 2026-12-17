// FUN_overlay_11__02122968 - readable. matched: src/ov011/FUN_overlay_11__02122968.c
/* Switch the 3D preview stage camera and background to the name-entry close-up preset. */
#define OV_SELF_02122968
#define OV011_CAMMGR_DATA_SYM
#include "psz_ov011.h"

#ifdef __cplusplus
extern "C" {
#endif

void CharCreate_PreviewEnterNameCamera(char *preview)
{
    CharCreateCameraMgr *cam_mgr = g_CharCreate_CameraMgr;
    char *camera;

    if (cam_mgr) {
        camera = OV_CPTR(cam_mgr->cameras[cam_mgr->active_idx]);
        if (camera) {
            QuestCamCtrl_ResetPresets(camera);
            QuestCamera_ResetAndRefresh(camera);
            OV_U32_AT(camera, 192) = 0;
            OV_PTR(CharCreateCameraResetIface *, camera)->ResetCamera();
        }
    }
    if (!OV_U32_AT(preview, 52)) {
        CharCreate_PreviewSetupBg(preview, 1);
        OV_U32_AT(preview, 52) = 1;
    }
}

#ifdef __cplusplus
}
#endif
