// FUN_overlay_20__0219aa48 - readable. matched: src/ov020/FUN_overlay_20__0219aa48.c
/* Disable body colliders and enter airborne crash or ground death based on altitude. */
#define OV_SELF_0219AA48
#include "psz_ov020.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossReyburn_DeathEnter(int *self) {
    int *owner = OV_PTR(int *, self[1]);
    ColliderList_SetSlotActive(owner, 0, 0);
    ColliderList_SetSlotActive(owner, 1, 0);
    ColliderList_SetSlotActive(owner, 2, 0);
    ColliderList_SetSlotActive(owner, 3, 0);
    if ((((owner[59] & 16)) ? 1 : 0) || (((owner[59] & 32)) ? 1 : 0)) {
        BossReyburn_DeathBeginAirFall(self);
        self[3] = 0;
    } else {
        BossReyburn_DeathBeginGround(self);
        self[3] = 1;
    }
}

#ifdef __cplusplus
}
#endif
