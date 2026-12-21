// FUN_overlay_12__0211ee00 - readable. matched: src/ov012/FUN_overlay_12__0211ee00.c
/* Read a single bounds-checked bit from a voucher bit-vector view. */
#define OV_SELF_0211EE00
#include "psz_ov012_a.h"

int CityFacA_BitVecReadBit(const CityFacA_View_0211EE00 *view) {
    const unsigned int *words; unsigned int index = view->index; words = view->words; if (index >= 258) { MSL_FPrintF(g_CityFacA_BitVecReadErrStr); MSL_Abort(); } return (words[index >> 5] & (1u << (index & 31))) != 0;
}
