// FUN_overlay_12__02122f50 - readable. matched: src/ov012/FUN_overlay_12__02122f50.c
/* Look up a character code for indices 0..49, returning 0 otherwise. */
#define OV_SELF_02122F50
#include "psz_ov012_a.h"

unsigned int CityFacA_KeyGridGetCharCode(void *self, unsigned int index) { if(index<=49) return CityFacA_KeyGridGetFlat(self,index); return 0; }
