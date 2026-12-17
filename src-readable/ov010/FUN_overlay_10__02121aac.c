// FUN_overlay_10__02121aac - readable. matched: src/ov010/FUN_overlay_10__02121aac.c
/* Multiple-inheritance thunk adjusting ProfileMenu subobject by -144 before destructor. */
#define OV_SELF_02121930
#include "psz_ov010.h"

struct A_02121aac {
    int basePad[35];
    virtual void anchor();
};

struct B_02121aac {
    virtual void WifiMenu_ProfileMenu_Dtor();
};

struct C_02121aac : A_02121aac, B_02121aac {
    virtual void WifiMenu_ProfileMenu_Dtor();
};

void C_02121aac::WifiMenu_ProfileMenu_Dtor()
{
    return;
}
