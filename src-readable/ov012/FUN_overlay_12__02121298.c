// FUN_overlay_12__02121298 - readable. matched: src/ov012/FUN_overlay_12__02121298.c
/* Return nonzero when the hub selection index is 2 or 3. */
#define OV_SELF_02121298
#include "psz_ov012_a.h"

int CityFacA_HubIsLowerSelection(unsigned int *p) {int valid=p[6]==3 || p[6]==2;if(valid)return 1;return 0;}
