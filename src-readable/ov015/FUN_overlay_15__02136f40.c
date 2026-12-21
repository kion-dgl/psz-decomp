// FUN_overlay_15__02136f40 - readable. matched: src/ov015/FUN_overlay_15__02136f40.c
/* Allocate a 4-tile-aligned OBJ VRAM range forward or backward under IRQ lock. */
#define OV_SELF_02136F40
#include "psz_ov015_b.h"

WifiPlayB_02136F40_Node *WifiPlayB_AllocObjVramBlock(int bank, int size, int forward, unsigned int *out) {
    WifiPlayB_02136F40_Node *node = WifiPlayB_RingQueuePop(g_WifiPlayB_ObjVramBanks[bank].pool);
    WifiPlayB_02136F40_Node *cur;
    unsigned int irq;
    int units = ((size + 3) & ~3) >> 2;
    node->count = units;
    irq = OS_DisableIrqMask(1);
    if (forward) {
        for (cur = &g_WifiPlayB_ObjVramBanks[bank].head; cur != &g_WifiPlayB_ObjVramBanks[bank].tail; cur = cur->next) {
            WifiPlayB_02136F40_Node *next = cur->next;
            int pos = cur->start + cur->count;
            if (pos + units <= next->start) {
                node->start = pos;
                WifiPlayB_ListInsertBefore(next, node);
                break;
            }
        }
        if (cur == &g_WifiPlayB_ObjVramBanks[bank].tail)
            OS_Terminate();
    } else {
        for (cur = &g_WifiPlayB_ObjVramBanks[bank].tail; cur != &g_WifiPlayB_ObjVramBanks[bank].head; cur = cur->prev) {
            WifiPlayB_02136F40_Node *prev = cur->prev;
            int pos = cur->start - units;
            if (pos >= prev->start + prev->count) {
                node->start = pos;
                WifiPlayB_ListInsertBefore(cur, node);
                break;
            }
        }
        if (cur == &g_WifiPlayB_ObjVramBanks[bank].head)
            OS_Terminate();
    }
    *out = node->start;
    OS_EnableIrqMask(irq);
    return node;
}
