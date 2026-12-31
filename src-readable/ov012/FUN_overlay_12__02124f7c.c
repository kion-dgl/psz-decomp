// FUN_overlay_12__02124f7c - readable. matched: src/ov012/FUN_overlay_12__02124f7c.c
/* Construct the Password Machine resource holder and two BG layer wrappers. */
#define OV_SELF_02124F7C
#define OV012A_V_CRT_CONSTRUCT_ARRAY_1
#include "psz_ov012_a.h"

void *CityFacA_PassMachineResHolderCtor(int *self){int i;self[0]=((unsigned int)g_CityFacA_PassResHolderVtbl + 0u);self[1]=-1;self[4]=0;crt_construct_array(self+5,2,4,(CityFacA_Lifecycle_02124F7C)((unsigned int)g_BgHolderCtorThumb + 0u),(CityFacA_Lifecycle_02124F7C)((unsigned int)g_BgHolderDtorThumb + 0u));for(i=0;i<2;i++)self[2+i]=-1;return self;}
