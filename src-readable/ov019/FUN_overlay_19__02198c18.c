// FUN_overlay_19__02198c18 - readable. matched: src/ov019/FUN_overlay_19__02198c18.c
/* Apply a locally broadcast action packet to Dark Falz's AI controller when acting as online host. */
#define OV_SELF_02198C18
#include "psz_ov019.h"

void BossDarkFalz_ApplyLocalActionPacket(void **actor_words, char *packet)
{
    if (BossDarkFalz_IsOnlineHost())
        BossDarkFalz_AiReceiveCmd(actor_words[4], packet + 12);
}
