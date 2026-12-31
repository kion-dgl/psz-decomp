// FUN_overlay_12__0212c7e8 - readable. matched: src/ov012/FUN_overlay_12__0212c7e8.c
/* Return whether a BG layer slot has a ready backing data object. */
#define OV_SELF_0212C7E8
#include "psz_ov012_b.h"

unsigned CityFacB_BgLayer_IsReady(unsigned **owner) {
    unsigned *child=*owner;
    if(child) return BgLayerData_IsReady(child);
    return 0;
}
