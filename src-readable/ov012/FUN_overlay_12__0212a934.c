// FUN_overlay_12__0212a934 - readable. matched: src/ov012/FUN_overlay_12__0212a934.c
/* Reset both state handler member-function pointers to null. */
#define OV_SELF_0212A934
#include "psz_ov012_b.h"

void *CityFacB_TradeMgr_ClearHandlers(unsigned int *self) {
    *OV_PTR(Pair *, (self + 18)) = g_Arm9_NullMemberPtr;
    *OV_PTR(Pair *, (self + 20)) = g_Arm9_NullMemberPtr;
    return self;
}
