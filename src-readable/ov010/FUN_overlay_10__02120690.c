// FUN_overlay_10__02120690 - readable. matched: src/ov010/FUN_overlay_10__02120690.c
/* Multiple-inheritance thunk adjusting FriendActionMenu subobject by -144 before destructor. */
#define OV_SELF_021203C8
#include "psz_ov010.h"

struct A_02120690 {
    int basePad[35];
    virtual void anchor();
};

struct B_02120690 {
    virtual void WifiMenu_FriendAction_Dtor();
};

struct C_02120690 : A_02120690, B_02120690 {
    virtual void WifiMenu_FriendAction_Dtor();
};

void C_02120690::WifiMenu_FriendAction_Dtor()
{
    return;
}
