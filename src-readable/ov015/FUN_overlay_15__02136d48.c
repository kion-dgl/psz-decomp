// FUN_overlay_15__02136d48 - readable. matched: src/ov015/FUN_overlay_15__02136d48.c
/* Insert a node before a target in a doubly-linked list under IRQ mask. */
#define OV_SELF_02136D48
#include "psz_ov015_b.h"

void WifiPlayB_ListInsertBefore(unsigned int *p, unsigned int *node) {
    unsigned int mask=OS_DisableIrqMask(1);
    (OV_U32PTR(p[0]))[1]=OV_U32(node);
    node[0]=p[0];
    node[1]=OV_U32(p);
    p[0]=OV_U32(node);
    OS_EnableIrqMask(mask);
}
