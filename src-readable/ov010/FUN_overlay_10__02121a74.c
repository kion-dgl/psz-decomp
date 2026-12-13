// FUN_overlay_10__02121a74 - readable. matched: src/ov010/FUN_overlay_10__02121a74.c
/* Multiple-inheritance thunk adjusting ProfileMenu subobject by -144 before confirm. */
#define OV_SELF_02121950
#include "psz_ov010.h"

struct A_02121a74 {
    int basePad[35];
    virtual void anchor();
};

struct B_02121a74 {
    virtual void WifiMenu_ProfileMenu_Confirm();
};

struct C_02121a74 : A_02121a74, B_02121a74 {
    virtual void WifiMenu_ProfileMenu_Confirm();
};

void C_02121a74::WifiMenu_ProfileMenu_Confirm()
{
    return;
}
