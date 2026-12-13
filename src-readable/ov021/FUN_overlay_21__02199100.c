// FUN_overlay_21__02199100 - readable. matched: src/ov021/FUN_overlay_21__02199100.c
/* Write a command or mode word to all four tentacle sub-controllers. */
#define OV_SELF_02199100
#include "psz_ov021.h"

void BossOctoDiablo_BroadcastTentacleCmd(char *actor, unsigned int cmd_value)
{
    int idx;
    for (idx = 0; idx < 4; idx++) {
        char *tentacles = OV_PTR_AT(char *, actor, 0xec);
        OV021_U32_STRIDE(tentacles, idx, 0xbc, 0x1c) = cmd_value;
    }
}
