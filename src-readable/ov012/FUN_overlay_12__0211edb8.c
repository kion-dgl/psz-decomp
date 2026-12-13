// FUN_overlay_12__0211edb8 - readable. matched: src/ov012/FUN_overlay_12__0211edb8.c
/* Return a bounds-checked slice pointer within a voucher bit vector. */
#define OV_SELF_0211EDB8
#define OV012A_ARM_MSL_ABORT
#define OV012A_ARM_MSL_FPRINTF
#include "psz_ov012_a.h"

unsigned int *CityFacA_BitVecSlice(unsigned int *self, unsigned int index, int enabled) {
    unsigned int mask;
    unsigned int word;
    if (index >= 258) {
        MSL_FPrintF(g_CityFacA_BitVecSliceErrStr);
        MSL_Abort();
    }
    word = index >> 5;
    mask = 1U << (index & 31);
    if (enabled)
        self[word] |= mask;
    else
        self[word] &= ~mask;
    return self;
}
