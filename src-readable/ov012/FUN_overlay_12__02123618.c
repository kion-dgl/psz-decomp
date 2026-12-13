// FUN_overlay_12__02123618 - readable. matched: src/ov012/FUN_overlay_12__02123618.c
/* Check whether the soft keyboard is ready to accept directional or key input. */
#define OV_SELF_02123618
#include "psz_ov012_a.h"

int CityFacA_SoftKbdCanAcceptInput(unsigned char *self) {
    int group;
    switch (CityFacA_SoftKbdGetLayoutMode(self)) {
    case 0:
        return OV012A_DEREF_S32(self + 236);
    case 1:
        return OV012A_DEREF_S32(self + 248);
    case 2:
    case 4:
        group = OV012A_DEREF_S32(self + 152);
        if (group >= 0 && group < 2) {
            if (OV012A_DEREF_S32(self + 32 + 24 * group) != 1)
                return OV012A_DEREF_S32(self + 240);
            return OV012A_DEREF_S32(self + 248);
        }
        return -1;
    case 3:
        return OV012A_DEREF_S32(self + 244);
    case 5:
        return OV012A_DEREF_S32(self + 244);
    }
    return -1;
}
