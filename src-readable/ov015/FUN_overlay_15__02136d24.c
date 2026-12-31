// FUN_overlay_15__02136d24 - readable. matched: src/ov015/FUN_overlay_15__02136d24.c
/* Unlink an intrusive doubly-linked list node under IRQ mask protection. */
#define OV_SELF_02136D24
#include "psz_ov015_b.h"

void WifiPlayB_ListUnlinkNode(unsigned int *p) {
    unsigned int mask=OS_DisableIrqMask(1);
    (OV_U32PTR(p[0]))[1]=p[1];
    (OV_U32PTR(p[1]))[0]=p[0];
    p[1]=0;
    p[0]=0;
    OS_EnableIrqMask(mask);
}
