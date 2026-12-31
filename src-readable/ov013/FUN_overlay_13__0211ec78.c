// FUN_overlay_13__0211ec78 - readable. matched: src/ov013/FUN_overlay_13__0211ec78.c
/* Shut down the party wait room menu's UI resources and free the menu allocation. */
#define OV_SELF_0211ec78
#include "psz_ov013.h"

MpWaitRoomMenu *MpWaitRoomMenu_DeletingDtor(MpWaitRoomMenu *menu)
{
    menu->vtable = g_MpLobby_WaitRoomVtable;
    TextBoxCanvas_ClearSurface(&menu->status_box, 0);
    PaletteFade_Reset(&menu->status_box);
    TouchMenuMgr_Shutdown();
    MenuMgr_ReleaseInactiveOwner();
    MP_SAFE_DELETE(menu->prompt_sprite, SpriteMgr_AttachObject);
    PaletteFade_NullCallback(&menu->status_box);
    psz_delete(menu);
    return menu;
}
