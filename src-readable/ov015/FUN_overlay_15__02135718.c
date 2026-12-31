// FUN_overlay_15__02135718 - readable. matched: src/ov015/FUN_overlay_15__02135718.c
/* Allocate a contiguous OAM range forward or backward under IRQ lock. */
#define OV_SELF_02135718
#include "psz_ov015_b.h"

WifiPlayB_02135718_Node *WifiPlayB_AllocOamSprite(unsigned int bank, unsigned int count, int forward)
{
    WifiPlayB_02135718_Node *node = WifiPlayB_RingQueuePop(g_WifiPlayB_SpriteBanks[bank].pool);
    unsigned int irq = OS_DisableIrqMask(1);
    WifiPlayB_02135718_Node *current, *adjacent;
    unsigned int pos;
    if (forward) {
        for (current = &g_WifiPlayB_SpriteBanks[bank].head; current != &g_WifiPlayB_SpriteBanks[bank].tail; current = adjacent) {
            adjacent = current->next;
            pos = current->start + (OV_U32(current->count) << 3);
            if (pos + (count << 3) <= adjacent->start) {
                node->start = pos;
                WifiPlayB_ListInsertBefore(adjacent, node);
                break;
            }
        }
        if (current == &g_WifiPlayB_SpriteBanks[bank].tail) OS_Terminate();
    } else {
        for (current = &g_WifiPlayB_SpriteBanks[bank].tail; current != &g_WifiPlayB_SpriteBanks[bank].head; current = adjacent) {
            adjacent = current->prev;
            pos = current->start - (count << 3);
            if (pos >= adjacent->start + (OV_U32(adjacent->count) << 3)) {
                node->start = pos;
                WifiPlayB_ListInsertBefore(current, node);
                break;
            }
        }
        if (current == &g_WifiPlayB_SpriteBanks[bank].head) OS_Terminate();
    }
    OS_EnableIrqMask(irq);
    node->count = count;
    return node;
}
