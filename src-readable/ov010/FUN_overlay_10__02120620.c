// FUN_overlay_10__02120620 - readable. matched: src/ov010/FUN_overlay_10__02120620.c
/* Multiple-inheritance thunk adjusting FriendActionMenu subobject by -144 before update. */
#define OV_SELF_021205A4
#include "psz_ov010.h"

struct A_02120620 {
    int basePad[35];
    virtual void anchor();
};

struct B_02120620 {
    virtual void WifiMenu_FriendAction_Update();
};

struct C_02120620 : A_02120620, B_02120620 {
    virtual void WifiMenu_FriendAction_Update();
};

void C_02120620::WifiMenu_FriendAction_Update()
{
    return;
}
