// FUN_overlay_12__021232b0 - readable. matched: src/ov012/FUN_overlay_12__021232b0.c
/* Return the soft-keyboard singleton, lazily creating it with default config. */
#define OV_SELF_021232B0
#include "psz_ov012_a.h"

void *CityFacA_SoftKbdGetInstance(void) {if(!g_CityFacA_SoftKbdSingleton.f[1]){int defaults[2];defaults[0]=0;defaults[1]=-1;CityFacA_SoftKbdCreate(defaults);}return g_CityFacA_SoftKbdSingleton.f[1];}
