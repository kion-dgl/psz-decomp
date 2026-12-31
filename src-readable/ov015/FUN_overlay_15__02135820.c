// FUN_overlay_15__02135820 - readable. matched: src/ov015/FUN_overlay_15__02135820.c
/* Hide all OAM entries in a sprite node, unlink it, and return it to pool. */
#define OV_SELF_02135820
#include "psz_ov015_b.h"

void WifiPlayB_FreeOamSprite(WifiPlayB_02135820_Obj *s) {
    unsigned *p = s->p;
    int screen = 0;
    int i;
    for (i = 0; i < s->count; i++) {
        *p = (*p & 0xc1fffcff) | 0x200;
        p += 2;
    }
    WifiPlayB_ListUnlinkNode(s);
    if (OV_U32(s) >= OV_U32((g_WifiPlayB_SpriteBanks + 1))) screen = 1;
    WifiPlayB_RingQueuePush(g_WifiPlayB_SpriteBanks[screen].pool, s);
}
