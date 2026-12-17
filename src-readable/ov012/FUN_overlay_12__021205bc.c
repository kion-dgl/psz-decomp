// FUN_overlay_12__021205bc - readable. matched: src/ov012/FUN_overlay_12__021205bc.c
/* Return the auxiliary parameter for the currently highlighted quest entry. */
#define OV_SELF_021205BC
#include "psz_ov012_a.h"

unsigned int CityFacA_QuestListGetSelectedParam(unsigned int *p, int mode) {
    if (mode == 3) return OV012A_DEREF_U32(OV_CPTR(p) + p[757] * 12 + 60);
    if (mode == 2) return (OV_PTR(unsigned int *, OV_CPTR(p) + p[757] * 8))[111];
    return ~0U;
}
