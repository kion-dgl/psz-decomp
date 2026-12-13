// FUN_overlay_12__02122e40 - readable. matched: src/ov012/FUN_overlay_12__02122e40.c
/* Increment the cursor row, wrapping to zero past the last row. */
#define OV_SELF_02122E40
#include "psz_ov012_a.h"

void *CityFacA_SoftKbdCursorDown(int *self) { int limit=self[2]-1; int current=self[4]; if(current<limit) current++; else current=0; self[4]=current; return self; }
