// FUN_overlay_18__02122d88 - readable. matched: src/ov018/FUN_overlay_18__02122d88.c
/* Reset preview camera presets and restore main BG3 to the customization backdrop. */
#define OV_SELF_02122D88
#include "psz_ov018.h"

void WirelessMenu_StageEnterCustomView(unsigned char *stage)
{
    WirelessMenuCameraMgr *cam_mgr = g_WirelessMenu_CameraMgr;
    if (cam_mgr) {
        void *active_cam = cam_mgr->children[cam_mgr->index];
        if (active_cam)
            QuestCamCtrl_ResetPresets(active_cam);
    }
    if (OV_S32_AT(stage, 52)) {
        WirelessMenu_StageLoadBg3(stage, 0);
        OV_S32_AT(stage, 52) = 0;
    }
}
