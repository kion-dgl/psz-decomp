// FUN_overlay_12__021257c8 - readable. matched: src/ov012/FUN_overlay_12__021257c8.c
/* Return nonzero when the soft keyboard singleton reports cancellation (state 2). */
#define OV_SELF_021257C8
#include "psz_ov012_a.h"

int CityFacA_PassMachineIsKbdCancel(void) { return CityFacA_SoftKbdGetResultState(CityFacA_SoftKbdGetInstance())==2; }
