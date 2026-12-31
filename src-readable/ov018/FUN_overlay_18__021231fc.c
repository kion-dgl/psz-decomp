// FUN_overlay_18__021231fc - readable. matched: src/ov018/FUN_overlay_18__021231fc.c
/* Forward the preview character actor's scale parameter to the active stage camera. */
#define OV_SELF_021231FC
#include "psz_ov018.h"

void WirelessMenu_StageUpdateHudScale(unsigned int *stage)
{
    WirelessMenuCameraMgr *cam_mgr = g_WirelessMenu_CameraMgr;
    if (cam_mgr) {
        unsigned int *actor_obj = OV_PTR(unsigned int *, stage[5]);
        if (actor_obj) {
            void *active_cam = cam_mgr->children[cam_mgr->index];
            if (active_cam)
                QuestHud_SetScaledParam(active_cam, actor_obj[55]);
        }
    }
}
