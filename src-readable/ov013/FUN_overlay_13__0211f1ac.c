// FUN_overlay_13__0211f1ac - readable. matched: src/ov013/FUN_overlay_13__0211f1ac.c
/* Initialize display layers, camera, archives, audio, HUD, and initial submenu when entering the lobby scene. */
#define OV_SELF_0211f1ac
#include "psz_ov013.h"

void MpLobby_EnterScene(void)
{
    MpCameraCreateDesc cam_desc;
    MpStageCameraMgr *cam_mgr;
    void *active_cam;

    OV_REG_BG0CNT_MAIN &= ~3u;
    OV_REG_BG1CNT_MAIN = (OV_REG_BG1CNT_MAIN & ~3u) | 1u;
    MpLobby_DisableMainBgLayers(1);
    MpLobby_DisableMainBgLayers(2);
    MpLobby_DisableMainBgLayers(4);
    MpLobby_DisableMainBgLayers(8);

    PartyIdHolder_Reset(&g_GameConfig);
    cam_desc = g_MpLobby_CameraCreateDesc;
    Camera3D_Create(&cam_desc);

    cam_mgr = g_StageCameraMgr;
    if (cam_mgr) {
        active_cam = cam_mgr->camera_slots[cam_mgr->active_slot_index];
        if (active_cam)
            AreaCam_ApplyPresetMode(active_cam, 3);
    }

    PlayerManager_Create(0);
    ZarcTable_ExtractAll(&g_ZarcTableState, &g_MpLobby_ZarcWorkBuf, 0x32000);
    SaveBufMgr_AllocSlots();
    MagMgr_Startup();
    SubHudMgr_EnsureInit();
    SoundMgr_LoadSeq(23, 5);
    SoundMgr_PlayBgm(23, 5);
    AudioMgr_SetTrackParam(1, -1);
    SubHudMgr_Create();
    MsgTableMgr_Create();

    MpLobby_ResetSceneCore(&g_MpLobby_State.core);
    g_MpLobby_State.core.holder.menu_index = 0;
    g_MpLobby_State.core.holder.fade_mode = 0;
    HudMgr_CreateSingleton();
    if (!g_MpLobby_State.core.holder.active_menu)
        g_MpLobby_State.core.holder.active_menu = MpLobby_CreateSubMenu(g_MpLobby_State.core.holder.menu_index, 0);
    g_MpLobby_State.core.holder.pending_event.event_type = 2;
    ScreenFade_Start(g_MpLobby_State.core.holder.fade_mode, 1, 2);

    switch (g_NetSession[4]) {
    case 0:
        NetManager_InitMode(2);
        g_MpLobby_State.core.net_phase = 0;
        break;
    case 1:
    case 2:
    case 3:
        break;
    }
}
