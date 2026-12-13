// FUN_overlay_10__02121a90 - readable. matched: src/ov010/FUN_overlay_10__02121a90.c
/* Multiple-inheritance thunk adjusting ProfileMenu subobject by -144 before deleting destructor. */
#define OV_SELF_0212193C
#include "psz_ov010.h"

struct A_02121a90 {
    int basePad[35];
    virtual void anchor();
};

struct B_02121a90 {
    virtual void WifiMenu_ProfileMenu_DeletingDtor();
};

struct C_02121a90 : A_02121a90, B_02121a90 {
    virtual void WifiMenu_ProfileMenu_DeletingDtor();
};

void C_02121a90::WifiMenu_ProfileMenu_DeletingDtor()
{
    return;
}
