// FUN_overlay_12__02122fb0 - readable. matched: src/ov012/FUN_overlay_12__02122fb0.c
/* Destroy and free the soft-keyboard singleton and clear its global pointer. */
#define OV_SELF_02122FB0
#include "psz_ov012_a.h"

void CityFacA_SoftKbdDestroy(void) {void *p=g_CityFacA_SoftKbdSingleton.f[1];if(p){if(p){CityFacA_SoftKbdDtor(p);psz_delete(p);}g_CityFacA_SoftKbdSingleton.f[1]=0;}}
