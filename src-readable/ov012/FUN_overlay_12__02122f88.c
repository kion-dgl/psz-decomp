// FUN_overlay_12__02122f88 - readable. matched: src/ov012/FUN_overlay_12__02122f88.c
/* Lazily allocate and construct the soft-keyboard singleton with a descriptor. */
#define OV_SELF_02122F88
#define OV012A_V_PSZ_NEW_1
#include "psz_ov012_a.h"

void CityFacA_SoftKbdCreate(const void *descriptor) {if(!g_CityFacA_SoftKbdSingleton.f[1]){void *p=psz_new(260);if(p)p=CityFacA_SoftKbdCtor(p,descriptor);g_CityFacA_SoftKbdSingleton.f[1]=p;}}
