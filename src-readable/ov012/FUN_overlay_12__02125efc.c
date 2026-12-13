// FUN_overlay_12__02125efc - readable. matched: src/ov012/FUN_overlay_12__02125efc.c
/* Set the dialog box default choice index and mark its redraw flag. */
#define OV_SELF_02125EFC
#include "psz_ov012_a.h"

void *CityFacA_DialogBoxSetSelection(unsigned int *self, unsigned int value) { self[21]=value; self[24]=(self[24]&~2u)|1; return self; }
