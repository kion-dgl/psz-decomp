// FUN_overlay_12__0212f410 - readable. matched: src/ov012/FUN_overlay_12__0212f410.c
/* Handle cancel input in the Bestiary by starting exit. */
#define OV_SELF_0212F410
#include "psz_ov012_b.h"

int CityFacB_Bestiary_OnCancel(unsigned int *self) {
    if(self[16]!=4) return 0;
    CityFacB_Bestiary_BeginExit(self);
    return 1;
}
