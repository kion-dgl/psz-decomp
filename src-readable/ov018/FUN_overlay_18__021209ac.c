// FUN_overlay_18__021209ac - readable. matched: src/ov018/FUN_overlay_18__021209ac.c
/* Invoke the begin-transfer VRAM bank mapping callback for the given transfer kind. */
#define OV_SELF_021209AC
#include "psz_ov018.h"

void WirelessMenu_AnimBeginVramTransfer(void *unused_player, int transfer_kind)
{
    WirelessMenuVoidFn begin_fn = g_WirelessMenu_VramBeginTable[transfer_kind];
    if (begin_fn)
        begin_fn();
}
