// FUN_overlay_12__0212796c - readable. matched: src/ov012/FUN_overlay_12__0212796c.c
/* Construct the custom shop resource holder with two embedded BG layer wrappers. */
#define OV_SELF_0212796C
#define OV012A_V_CRT_CONSTRUCT_ARRAY_2
#include "psz_ov012_a.h"

void *CityFacA_CustomShopResCtor(int *self){self[0]=((unsigned int)g_CityFacA_CustomShopResVtbl + 0u);self[1]=-1;self[2]=-1;self[3]=-1;self[4]=0;crt_construct_array(self+5,2,4,(CityFacA_Lifecycle_0212796C)((unsigned int)g_BgHolderCtorThumb + 0u),(CityFacA_Lifecycle_0212796C)((unsigned int)g_BgHolderDtorThumb + 0u));return self;}
