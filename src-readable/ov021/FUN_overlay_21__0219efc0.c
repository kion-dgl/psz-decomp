// FUN_overlay_21__0219efc0 - readable. matched: src/ov021/FUN_overlay_21__0219efc0.c
/* Initialize turn state by clearing per-tentacle wait flags across all four records. */
#define OV_SELF_0219EFC0
#include "psz_ov021.h"

void BossOctoDiablo_State04TurnEnter(void **state)
{
    char *tentacles = OV_PTR_AT(char *, state[1], 0xec);
    int idx;
    for (idx = 0; idx < 4; idx++) {
        OV021_U32_STRIDE(tentacles, idx, 0xbc, 0x1c) = 0;
        OV021_U32_STRIDE(tentacles, idx, 0xbc, 0x24) = 0;
    }
}
