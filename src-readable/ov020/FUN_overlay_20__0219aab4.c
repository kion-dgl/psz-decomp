// FUN_overlay_20__0219aab4 - readable. matched: src/ov020/FUN_overlay_20__0219aab4.c
/* Dispatch death sub-phase between airborne fall and ground dissolve. */
#define OV_SELF_0219AAB4
#include "psz_ov020.h"

void BossReyburn_DeathUpdate(unsigned char *self) {
    switch (*OV_PTR(int *, (self + 12))) {
    case 0: BossReyburn_DeathUpdateAirFall(self); break;
    case 1: BossReyburn_DeathUpdateGround(self); break;
    }
}
