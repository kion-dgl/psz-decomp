// FUN_overlay_12__0212058c - readable. matched: src/ov012/FUN_overlay_12__0212058c.c
/* Return the entry category or type code for the active guild menu mode. */
#define OV_SELF_0212058C
#include "psz_ov012_a.h"

unsigned int CityFacA_QuestListGetSelectedType(unsigned int *p, int mode) {
    if (mode == 3) return OV012A_DEREF_U32(OV_CPTR(p) + p[757] * 12 + 52);
    if (mode == 2) return (OV_PTR(unsigned int *, OV_CPTR(p) + p[757] * 8))[110];
    return ~0U;
}
