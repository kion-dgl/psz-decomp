// FUN_overlay_12__021257e0 - readable. matched: src/ov012/FUN_overlay_12__021257e0.c
/* Return nonzero when the soft keyboard singleton reports submission (state 1). */
#define OV_SELF_021257E0
#include "psz_ov012_a.h"

int CityFacA_PassMachineIsKbdSubmit(void) { return CityFacA_SoftKbdGetResultState(CityFacA_SoftKbdGetInstance())==1; }
