// FUN_overlay_20__0219e5f0 - readable. matched: src/ov020/FUN_overlay_20__0219e5f0.c
/* Start the flinch animation track on entering the flinch state. */
#define OV_SELF_0219E5F0
#include "psz_ov020.h"

void BossReyburn_FlinchEnter(void **self) {
    StageEvent_StartTrack(self[1],0x0,0x2,0x1000,0x0);
}
