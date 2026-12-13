// FUN_overlay_23__02199794 - readable. matched: src/ov023/FUN_overlay_23__02199794.c
/* Start the Booma chase animation track and reset its timer. */
#define OV_SELF_02199794
#include "psz_ov023.h"

void EnemyTower_BoomaChaseEnter(char *self) {
    StageEvent_StartTrack(OV_VPTR_AT(self, 4),0x0,0x3,0x1000,0x0);
    OV_U32_AT(self, 0xc)=0;
}
