// FUN_overlay_15__0213596c - readable. matched: src/ov015/FUN_overlay_15__0213596c.c
/* Set position of a single OAM entry or translate an entire multi-OAM sprite. */
#define OV_SELF_0213596C
#include "psz_ov015_b.h"

void WifiPlayB_SetSpritePos(WifiPlayB_0213596C_Obj *p, int index, int x, int y) {
    WifiPlayB_0213596C_Rec *records = p->records;
    if (index >= 0)
        WifiPlayB_0213596C_G2_SetOBJPosition(&records[index], x, y);
    else {
        int x0, y0;
        int dx, dy;
        int i;
        WifiPlayB_0213596C_G2_GetOBJPosition(&records[0], OV_U32PTR(&x0), OV_U32PTR(&y0));
        WifiPlayB_0213596C_G2_SetOBJPosition(&records[0], x, y);
        dx = x - x0;
        dy = y - y0;
        for (i = 1; i < p->count; i++) {
            int cx, cy;
            WifiPlayB_0213596C_G2_GetOBJPosition(&records[i], OV_U32PTR(&cx), OV_U32PTR(&cy));
            WifiPlayB_0213596C_G2_SetOBJPosition(&records[i], cx + dx, cy + dy);
        }
    }
}
