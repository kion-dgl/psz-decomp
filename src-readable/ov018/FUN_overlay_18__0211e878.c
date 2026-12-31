// FUN_overlay_18__0211e878 - readable. matched: src/ov018/FUN_overlay_18__0211e878.c
/* Construct the customization panel, reset appearance on class change, and load UI assets. */
#define OV_SELF_0211E878
#include "psz_ov018.h"

void *WirelessMenu_CustomizeCtor(int *panel)
{
    WirelessMenuProfile *profile;
    void *stage;
    panel[0] = OV_INT(g_WirelessMenu_CustomizeVtable);
    G2dBgLayer_Ctor(panel + 1);
    PaletteFade_Ctor(panel + 2);
    panel[17] = -1;
    WirelessMenu_OptionListCtor(panel + 18);
    panel[21] = 0;
    panel[22] = 1;
    panel[23] = 6;
    profile = &g_WirelessMenu_DraftProfile;
    if (g_WirelessMenu_OptionsFlags.flags[1] != 1) {
        unsigned int cur_class = profile->class_id;
        if (g_WirelessMenu_LastClassId != cur_class) {
            WirelessMenuCameraMgr *cam_mgr;
            WirelessMenu_ProfileResetAppearance(profile);
            profile->class_id = cur_class;
            g_WirelessMenu_LastClassId = profile->class_id;
            cam_mgr = g_WirelessMenu_CameraMgr;
            if (cam_mgr) {
                void *active_cam = cam_mgr->children[cam_mgr->index];
                if (active_cam)
                    QuestCamera_ResetAndRefresh(active_cam);
            }
        }
    } else
        panel[23] = 5;
    WirelessMenu_CustomizeLoadRes(panel, profile);
    WirelessMenu_CustomizeSetupOptions(panel, profile);
    WirelessMenu_CustomizeInitCanvas(panel, 30, 144, 172, 12);
    stage = WirelessMenu_StageGetInstanceB();
    if (stage)
        WirelessMenu_StageEnterCustomView(stage);
    return panel;
}
