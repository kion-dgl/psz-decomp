// FUN_overlay_12__021209f8 - readable. matched: src/ov012/FUN_overlay_12__021209f8.c
/* Construct a sub-facility screen wrapper and zero its three state words. */
#define OV_SELF_021209F8
#include "psz_ov012_a.h"

void *CityFacA_SubFacilityScreenCtor(unsigned int *p) {CityFacA_ScreenBaseCtor(p);p[0]=((unsigned int)g_CityFacA_SubFacilityVtbl);p[1]=0;p[2]=0;p[3]=0;return p;}
