// FUN_overlay_4__02128f18 - readable. matched: src/ov004/FUN_overlay_4__02128f18.c
/* Poll asynchronous save completion and start friend-list sync when in multiplayer. */
#define OV_SELF_02128F18
#include "psz_ov004.h"

void FieldHud_SaveMenuPollSave(int *p)
{
    if (!Gp3_SaveMgrIsBusy(EquipBag_GetInstance())) {
        if (G8NetMode_IsMultiplayer(OV_VPTR(g_FieldHud_LinkConfig))) {
            if (FriendSave_BeginAsyncLoad()==1)p[4]=4;
            else {
                FieldHud_SaveMenuDrawPromptDone(p);
                p[4]=6;
            }
        } else {
            FieldHud_SaveMenuDrawPromptMsg(p);
            p[4]=5;
        }
    }
}
