// FUN_overlay_13__0211ef30 - readable. matched: src/ov013/FUN_overlay_13__0211ef30.c
/* Select and render the alternating wait room status banner for the current role and state. */
#define OV_SELF_0211ef30
#include "psz_ov013.h"

void MpWaitRoomMenu_SetBanner(MpWaitRoomMenu *menu, int banner_page)
{
    if (banner_page < 0 || banner_page >= 2)
        return;
    if (OV_U32(menu->wait_state) <= 1 && menu->role_mode == 0 && !MpLobby_HasEnoughPeers()) {
        menu->banner_page = banner_page;
        MpWaitRoomMenu_SetStatusText(menu, 3, g_MpLobby_HostWaitBannerIds[banner_page]);
        menu->banner_timer = 90;
        return;
    }
    if (menu->wait_state >= 0 && menu->wait_state < 4) {
        menu->banner_page = banner_page;
        if (menu->role_mode == 0)
            MpWaitRoomMenu_SetStatusText(menu, 3, g_MpLobby_HostBannerIds[menu->wait_state][menu->banner_page]);
        else
            MpWaitRoomMenu_SetStatusText(menu, 3, g_MpLobby_GuestBannerIds[menu->wait_state][menu->banner_page]);
    }
    menu->banner_timer = 90;
}
