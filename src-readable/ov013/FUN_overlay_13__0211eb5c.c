// FUN_overlay_13__0211eb5c - readable. matched: src/ov013/FUN_overlay_13__0211eb5c.c
/* Construct the party wait room menu, initialize PictoChat touch UI, and display the initial status banner. */
#define OV_SELF_0211eb5c
#include "psz_ov013.h"

MpWaitRoomMenu *MpWaitRoomMenu_Ctor(MpWaitRoomMenu *menu, unsigned int role_mode)
{
    MpTextCanvasDesc banner_desc;
    void *hud_sys;
    void *prompt_sprite;

    menu->vtable = g_MpLobby_WaitRoomVtable;
    menu->role_mode = role_mode;
    menu->wait_state = 0;
    menu->need_clear_slot0 = 1;
    PaletteFade_Ctor(&menu->status_box);
    menu->prompt_sprite = 0;
    menu->banner_timer = 90;
    menu->banner_page = 0;

    if (menu->role_mode == 0) {
        hud_sys = HudSys_GetGlobalState();
        if (hud_sys)
            HudSlotGroup_ClearSlot(hud_sys, 0);
        menu->need_clear_slot0 = 0;
    }

    SubHudMgr_Destroy();
    prompt_sprite = psz_new(8);
    if (prompt_sprite)
        prompt_sprite = G8SoundSubHandler_Init(prompt_sprite);
    menu->prompt_sprite = prompt_sprite;

    PictoChatSys_ResetSession();
    TouchMenu_QueueTransition(5);
    PictoMode_SpawnActiveUi();
    AT1_MI_CpuFillFast(0, G10_GxSubBg0ScrPtr(), 2048);
    PaletteFade_UploadBlackPltt(&menu->status_box, 1);
    AT1_MI_CpuFillFast(0, G10_GxSubBg1ScrPtr(), 2048);
    AT1_MI_CpuFillFast(0, G10_GxSubBg1CharPtr(), 32);

    banner_desc = g_MpLobby_WaitBannerCanvasDesc;
    TextCanvas_InitFromDesc(&menu->status_box, &banner_desc);
    TextBoxCanvas_ClearSurface(&menu->status_box, 0);
    MpWaitRoomMenu_SetBanner(menu, 0);
    return menu;
}
