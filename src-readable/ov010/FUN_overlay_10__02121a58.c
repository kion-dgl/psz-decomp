// FUN_overlay_10__02121a58 - readable. matched: src/ov010/FUN_overlay_10__02121a58.c
/* Multiple-inheritance thunk adjusting ProfileMenu subobject by -144 before cancel. */
#define OV_SELF_02121994
#include "psz_ov010.h"

struct A_02121a58 {
    int basePad[35];
    virtual void anchor();
};

struct B_02121a58 {
    virtual void WifiMenu_ProfileMenu_Cancel();
};

struct C_02121a58 : A_02121a58, B_02121a58 {
    virtual void WifiMenu_ProfileMenu_Cancel();
};

void C_02121a58::WifiMenu_ProfileMenu_Cancel()
{
    return;
}
