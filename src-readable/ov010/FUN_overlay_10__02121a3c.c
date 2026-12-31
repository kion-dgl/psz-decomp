// FUN_overlay_10__02121a3c - readable. matched: src/ov010/FUN_overlay_10__02121a3c.c
/* Multiple-inheritance thunk adjusting ProfileMenu subobject by -144 before update. */
#define OV_SELF_021219F4
#include "psz_ov010.h"

struct A_02121a3c {
    int basePad[35];
    virtual void anchor();
};

struct B_02121a3c {
    virtual void WifiMenu_ProfileMenu_Update();
};

struct C_02121a3c : A_02121a3c, B_02121a3c {
    virtual void WifiMenu_ProfileMenu_Update();
};

void C_02121a3c::WifiMenu_ProfileMenu_Update()
{
    return;
}
