// FUN_overlay_18__0211f9c4 - readable. matched: src/ov018/FUN_overlay_18__0211f9c4.c
/* Release a temporary animation asset buffer and clear the caller's pointer. */
#define OV_SELF_0211F9C4
#include "psz_ov018.h"

void WirelessMenu_AnimFreeBuffer(void *unused_player, void **buf_ptr)
{
    if (buf_ptr && *buf_ptr) {
        psz_delete_array(*buf_ptr);
        *buf_ptr = 0;
    }
}
