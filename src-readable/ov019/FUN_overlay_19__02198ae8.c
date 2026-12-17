// FUN_overlay_19__02198ae8 - readable. matched: src/ov019/FUN_overlay_19__02198ae8.c
/* Forward an incoming remote action packet to Dark Falz's AI controller when not running as online host. */
#define OV_SELF_02198AE8
#include "psz_ov019.h"

void BossDarkFalz_OnRemoteActionPacket(void **actor_words, char *packet)
{
    if (BossDarkFalz_IsOnlineHost() != 1)
        BossDarkFalz_AiReceiveCmd(actor_words[4], packet + 12);
}
