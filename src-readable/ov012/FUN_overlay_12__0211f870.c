// FUN_overlay_12__0211f870 - readable. matched: src/ov012/FUN_overlay_12__0211f870.c
/* Set item count, visible row limit, and selection index, then clamp viewport. */
#define OV_SELF_0211F870
#include "psz_ov012_a.h"

void CityFacA_ScrollWindowConfigure(int *p, int count, int visible, int selected) {p[2]=selected;p[0]=count;p[1]=visible;CityFacA_ScrollWindowClamp(p);}
