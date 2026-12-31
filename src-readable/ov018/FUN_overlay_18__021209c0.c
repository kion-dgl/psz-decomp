// FUN_overlay_18__021209c0 - readable. matched: src/ov018/FUN_overlay_18__021209c0.c
/* Invoke the end-transfer VRAM bank restore callback for the given transfer kind. */
#define OV_SELF_021209C0
#include "psz_ov018.h"

void WirelessMenu_AnimEndVramTransfer(void *unused_player, int transfer_kind)
{
    WirelessMenuVoidFn end_fn = g_WirelessMenu_VramEndTable[transfer_kind];
    if (end_fn)
        end_fn();
}
