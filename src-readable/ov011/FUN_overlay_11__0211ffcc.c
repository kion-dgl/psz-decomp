// FUN_overlay_11__0211ffcc - readable. matched: src/ov011/FUN_overlay_11__0211ffcc.c
/* Free a temporary animation asset buffer and clear the caller's pointer slot. */
#define OV_SELF_0211FFCC
#include "psz_ov011.h"

void CharCreate_AnimFreeFile(void *player_unused, void **buf_slot)
{
    if (buf_slot && *buf_slot) {
        psz_delete_array(*buf_slot);
        *buf_slot = 0;
    }
}
