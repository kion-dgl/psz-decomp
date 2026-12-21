// FUN_overlay_12__0211f8c0 - readable. matched: src/ov012/FUN_overlay_12__0211f8c0.c
/* Refresh quest rows, initialize the remaining scroll window, and mark ready. */
#define OV_SELF_0211F8C0
#include "psz_ov012_a.h"

void CityFacA_QuestListInitViewport(int *p) {CityFacA_QuestListPopulateRows(p);CityFacA_ScrollWindowConfigure(OV_CPTR(p)+ 3020,p[109],8-p[4],p[2]);OV012A_DEREF_S32(OV_CPTR(p)+ 3036)=1;}
