// FUN_overlay_20__0219c3a4 - readable. matched: src/ov020/FUN_overlay_20__0219c3a4.c
/* Return non-zero if any slot in Reyburn's fireball pool is currently active. */
#define OV_SELF_0219C3A4
#include "psz_ov020.h"

#ifdef __cplusplus
extern "C" {
#endif

int BossReyburn_FireballPoolHasActive(BossReyburnFireballHost *actor_host)
{
    for (int slot_idx = 0; slot_idx < 6; slot_idx++) {
        int is_live = OV_BOOL_TEST(actor_host->entries[slot_idx].active != 0);
        if (is_live)
            return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
