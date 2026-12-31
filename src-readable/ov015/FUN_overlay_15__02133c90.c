// FUN_overlay_15__02133c90 - readable. matched: src/ov015/FUN_overlay_15__02133c90.c
/* Search connected child records by 6-byte MAC address and return its AID. */
#define OV_SELF_02133C90
#include "psz_ov015_b.h"

unsigned short WifiPlayB_MbFindChildByMac(const unsigned char *id) {
    WifiPlayB_02133C90_Table *p = g_WifiPlayB_MbParentCtx;
    unsigned short i;
    for (i = 1; i < 2; i++) {
        if (p->mask & (1 << i)) {
            WifiPlayB_02133C90_Rec *r = &p->recs[i - 1];
            if (id[0] == r->id[0] && id[1] == r->id[1] &&
                id[2] == r->id[2] && id[3] == r->id[3] &&
                id[4] == r->id[4] && id[5] == r->id[5])
                return p->recs[i - 1].val;
        }
    }
    return 0;
}
