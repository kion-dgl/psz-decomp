// FUN_overlay_10__02120674 - readable. matched: src/ov010/FUN_overlay_10__02120674.c
/* Multiple-inheritance thunk adjusting FriendActionMenu subobject by -144 before deleting destructor. */
#define OV_SELF_021203D4
#include "psz_ov010.h"

struct A_02120674 {
    int basePad[35];
    virtual void anchor();
};

struct B_02120674 {
    virtual void WifiMenu_FriendAction_DeletingDtor();
};

struct C_02120674 : A_02120674, B_02120674 {
    virtual void WifiMenu_FriendAction_DeletingDtor();
};

void C_02120674::WifiMenu_FriendAction_DeletingDtor()
{
    return;
}
