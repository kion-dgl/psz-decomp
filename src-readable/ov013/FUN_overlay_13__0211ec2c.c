// FUN_overlay_13__0211ec2c - readable. matched: src/ov013/FUN_overlay_13__0211ec2c.c
/* Shut down the party wait room menu's touch UI, prompt sprite, and status canvas without freeing self. */
#define OV_SELF_0211ec2c
#include "psz_ov013.h"

MpWaitRoomMenu *MpWaitRoomMenu_Dtor(MpWaitRoomMenu *menu)
{
    menu->vtable = g_MpLobby_WaitRoomVtable;
    TextBoxCanvas_ClearSurface(&menu->status_box, 0);
    PaletteFade_Reset(&menu->status_box);
    TouchMenuMgr_Shutdown();
    MenuMgr_ReleaseInactiveOwner();
    MP_SAFE_DELETE(menu->prompt_sprite, SpriteMgr_AttachObject);
    PaletteFade_NullCallback(&menu->status_box);
    return menu;
}
