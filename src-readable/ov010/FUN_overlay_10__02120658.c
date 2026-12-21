// FUN_overlay_10__02120658 - readable. matched: src/ov010/FUN_overlay_10__02120658.c
/* Multiple-inheritance thunk adjusting FriendActionMenu subobject by -144 before confirm. */
#define OV_SELF_02120520
#include "psz_ov010.h"

struct A_02120658 {
    int basePad[35];
    virtual void anchor();
};

struct B_02120658 {
    virtual void WifiMenu_FriendAction_Confirm();
};

struct C_02120658 : A_02120658, B_02120658 {
    virtual void WifiMenu_FriendAction_Confirm();
};

void C_02120658::WifiMenu_FriendAction_Confirm()
{
    return;
}
