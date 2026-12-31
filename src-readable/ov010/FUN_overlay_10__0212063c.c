// FUN_overlay_10__0212063c - readable. matched: src/ov010/FUN_overlay_10__0212063c.c
/* Multiple-inheritance thunk adjusting FriendActionMenu subobject by -144 before cancel. */
#define OV_SELF_0212057C
#include "psz_ov010.h"

struct A_0212063c {
    int basePad[35];
    virtual void anchor();
};

struct B_0212063c {
    virtual void WifiMenu_FriendAction_Cancel();
};

struct C_0212063c : A_0212063c, B_0212063c {
    virtual void WifiMenu_FriendAction_Cancel();
};

void C_0212063c::WifiMenu_FriendAction_Cancel()
{
    return;
}
