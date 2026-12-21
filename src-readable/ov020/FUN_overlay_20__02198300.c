// FUN_overlay_20__02198300 - readable. matched: src/ov020/FUN_overlay_20__02198300.c
/* Scale outgoing attack damage by 1.5x when Reyburn's enrage flag is active. */
#define OV_SELF_02198300
#include "psz_ov020.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossReyburn_ApplyEnrageDamageScale(unsigned int *p, int *target) {
    int ok = OV_BOOL_TEST(p[59] & 64);
    if (ok)
        target[50] = (int)(((long long)target[50] * 6144 + 2048) >> 12);
}

#ifdef __cplusplus
}
#endif
