// FUN_overlay_31__0219a1c8 - readable. matched: src/ov031/FUN_overlay_31__0219a1c8.c
/* Forward a decoded Blade network action command (cmd < 7) to the Blade AI controller. */
#define OV_SELF_0219A1C8
#include "psz_ov031.h"

void BossMother_BladeHandleNetCmd(BossMotherBladeActor *blade, unsigned char *pkt)
{
    void *ai = blade->ai_ctrl;

    if (ai && pkt[12] < 7)
        BossMother_BladeAiApplyNetCmd(ai, pkt[12], OV_S8_AT(pkt, 13), OV_U16_AT(pkt, 14));
}
