// FUN_overlay_12__02122dd0 - readable. matched: src/ov012/FUN_overlay_12__02122dd0.c
/* Look up the column and row dimensions for a soft-keyboard layout page. */
#define OV_SELF_02122DD0
#include "psz_ov012_a.h"

void CityFacA_SoftKbdGetPageDims(unsigned int *p, unsigned int *out, int index) {
    if (index >= 0 && index < 6) {
        int i;
        out[0] = p[index];
        for (i = 0; i < 4; i++) {
            unsigned int value = OV012A_DEREF_U32(OV_CPTR(p) + index * 16 + i * 4 + 24);
            if (i >= 0 && i < 4) out[i + 1] = value;
        }
    }
}
