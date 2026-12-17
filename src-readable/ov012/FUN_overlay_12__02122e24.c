// FUN_overlay_12__02122e24 - readable. matched: src/ov012/FUN_overlay_12__02122e24.c
/* Reset cursor coordinates to (0, 0) and store new column/row bounds. */
#define OV_SELF_02122E24
#include "psz_ov012_a.h"

void *CityFacA_SoftKbdCursorReset(unsigned int *self, unsigned int a, unsigned int b) { self[3]=0; self[4]=0; self[1]=a; self[2]=b; return self; }
