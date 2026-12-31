// FUN_overlay_12__02123bb0 - readable. matched: src/ov012/FUN_overlay_12__02123bb0.c
/* Map the active keyboard page flags to a layout mode identifier. */
#define OV_SELF_02123BB0
#include "psz_ov012_a.h"

int CityFacA_SoftKbdGetLayoutMode(unsigned char *s) {
    int a = OV012A_DEREF_S32(s);
    if (a >= 0 && a < 4) {
        int b = OV012A_DEREF_S32(s + 152);
        if (b >= 0 && b < 2)
            return g_CityFacA_SoftKbdModeTbl[a][b];
    }
    return -1;
}
