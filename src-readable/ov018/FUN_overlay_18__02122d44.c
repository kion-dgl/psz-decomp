// FUN_overlay_18__02122d44 - readable. matched: src/ov018/FUN_overlay_18__02122d44.c
/* Reset and lock the preview camera and switch main BG3 to the name-entry backdrop. */
#define OV_SELF_02122D44
#include "psz_ov018.h"

void WirelessMenu_StageEnterNameView(int *stage)
{
    WirelessMenuCameraMgr *cam_mgr = g_WirelessMenu_CameraMgr;
    int *active_cam;
    if (cam_mgr) {
        active_cam = OV_PTR(int *, cam_mgr->children[cam_mgr->index]);
        if (active_cam) {
            QuestCamCtrl_ResetPresets(active_cam);
            QuestCamera_ResetAndRefresh(active_cam);
            active_cam[48] = 0;
        }
    }
    if (!stage[13]) {
        WirelessMenu_StageLoadBg3(stage, 1);
        stage[13] = 1;
    }
}
