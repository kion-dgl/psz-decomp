// FUN_overlay_12__02120938 - readable. matched: src/ov012/FUN_overlay_12__02120938.c
/* Initialize the base facility screen and install the derived vtable. */
#define OV_SELF_02120938
#define OV012A_V_CITYFACA_SCREENBASECTOR_1
#include "psz_ov012_a.h"

void *CityFacA_FacilityScreenCtor(unsigned int *self) { CityFacA_ScreenBaseCtor(self); self[0]=((unsigned int)g_CityFacA_FacilityScreenVtbl); return self; }
