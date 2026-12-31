// FUN_overlay_12__0212c6cc - readable. matched: src/ov012/FUN_overlay_12__0212c6cc.c
/* Load a 2D background resource into a single BG layer slot. */
#define OV_SELF_0212C6CC
#include "psz_ov012_b.h"

void CityFacB_BgLayer_LoadSync(int *self, unsigned int resource) {
    G2dBgLayer_LoadSync(self,resource,self[1],self[2],self[3]);
}
