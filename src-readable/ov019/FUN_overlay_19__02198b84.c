// FUN_overlay_19__02198b84 - readable. matched: src/ov019/FUN_overlay_19__02198b84.c
/* Initialize a 4-byte Dark Falz network message header with version 1 and zeroed fields. */
#define OV_SELF_02198B84
#include "psz_ov019.h"

void BossDarkFalz_NetMsgInitHeader(char *hdr)
{
    hdr[0] = 1;
    hdr[1] = 0;
    hdr[2] = 0;
    hdr[3] = 0;
}
