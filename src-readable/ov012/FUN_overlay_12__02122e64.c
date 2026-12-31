// FUN_overlay_12__02122e64 - readable. matched: src/ov012/FUN_overlay_12__02122e64.c
/* Increment the cursor column, wrapping to zero past the last column. */
#define OV_SELF_02122E64
#include "psz_ov012_a.h"

void *CityFacA_SoftKbdCursorRight(int *self) { int limit=self[1]-1; int current=self[3]; if(current<limit) current++; else current=0; self[3]=current; return self; }
