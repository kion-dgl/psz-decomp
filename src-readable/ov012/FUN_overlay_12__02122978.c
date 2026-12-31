// FUN_overlay_12__02122978 - readable. matched: src/ov012/FUN_overlay_12__02122978.c
/* Construct a touch-menu facility screen with an embedded BG layer holder. */
#define OV_SELF_02122978
#include "psz_ov012_a.h"

void *CityFacA_TouchFacilityScreenCtor(unsigned int *p) {CityFacA_ScreenBaseCtor(p);p[0]=((unsigned int)g_CityFacA_TouchFacVtbl);G2dBgLayer_Ctor(p+1);p[2]=0;p[3]=0;return p;}
