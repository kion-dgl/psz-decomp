// FUN_overlay_18__021209d4 - readable. matched: src/ov018/FUN_overlay_18__021209d4.c
/* Execute the VRAM upload callback for a transfer record when its source pointer is non-null. */
#define OV_SELF_021209D4
#include "psz_ov018.h"

void WirelessMenu_AnimExecVramTransfer(void *unused_player, unsigned int *transfer_rec)
{
    if (transfer_rec[2])
        g_WirelessMenu_VramExecTable[transfer_rec[0]](OV_CVPTR(transfer_rec[2]), transfer_rec[1], transfer_rec[3]);
}
