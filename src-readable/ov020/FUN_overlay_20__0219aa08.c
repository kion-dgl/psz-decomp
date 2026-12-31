// FUN_overlay_20__0219aa08 - readable. matched: src/ov020/FUN_overlay_20__0219aa08.c
/* Start the stagger animation track on entering the stagger state. */
#define OV_SELF_0219AA08
#include "psz_ov020.h"

void BossReyburn_StaggerEnter(void **self) {
    StageEvent_StartTrack(self[1],0x0,0x3,0x1000,0x0);
}
