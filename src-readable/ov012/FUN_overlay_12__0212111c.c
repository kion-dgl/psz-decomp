// FUN_overlay_12__0212111c - readable. matched: src/ov012/FUN_overlay_12__0212111c.c
/* Wrap the 4-way hub cursor index within the range 0..3. */
#define OV_SELF_0212111C
#include "psz_ov012_a.h"

void *CityFacA_HubWrapSelection(int *self) { if(self[6]>=4) self[6]=0; else if(self[6]<0) self[6]=3; return self; }
