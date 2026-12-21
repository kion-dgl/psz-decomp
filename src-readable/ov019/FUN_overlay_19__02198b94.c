// FUN_overlay_19__02198b94 - readable. matched: src/ov019/FUN_overlay_19__02198b94.c
/* Populate the Dark Falz network message packet type, kind byte, and word count. */
#define OV_SELF_02198B94
#include "psz_ov019.h"

void *BossDarkFalz_NetMsgSetKindAndSize(unsigned char *msg, unsigned char pkt_kind, int byte_size)
{
    msg[2] = 4;
    msg[3] = 0;
    msg[0] = byte_size / 4;
    msg[8] = pkt_kind;
    return msg;
}
