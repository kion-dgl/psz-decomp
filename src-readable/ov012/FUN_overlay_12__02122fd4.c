// FUN_overlay_12__02122fd4 - readable. matched: src/ov012/FUN_overlay_12__02122fd4.c
/* Zero a soft-keyboard page slot header and its four sub-grid pointers. */
#define OV_SELF_02122FD4
#include "psz_ov012_a.h"

void *CityFacA_SoftKbdPageSlotCtor(unsigned int *p) {int i;p[0]=0;FbMem_ZeroBytes(p+1,16);p[5]=0;for(i=0;i<4;i++)p[i+1]=0;return p;}
