// FUN_overlay_12__02120a34 - readable. matched: src/ov012/FUN_overlay_12__02120a34.c
/* Allocate and construct the title/record sub-facility child controller. */
#define OV_SELF_02120A34
#define OV012A_V_PSZ_NEW_1
#include "psz_ov012_a.h"

void CityFacA_TitleListScreenEnter(void **self) { void *child=psz_new(36); if(child) child=CityFacA_TitleListExt_ChildCtor(child); self[1]=child; }
