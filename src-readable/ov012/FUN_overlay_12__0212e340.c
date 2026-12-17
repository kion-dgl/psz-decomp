// FUN_overlay_12__0212e340 - readable. matched: src/ov012/FUN_overlay_12__0212e340.c
/* Return the page size when fast-scroll is held, or 1 for single-step. */
#define OV_SELF_0212E340
#include "psz_ov012_b.h"

unsigned int CityFacB_Scroll_GetStepSize(unsigned int *self, unsigned int flag) { if(flag) return self[1]; return 1; }
