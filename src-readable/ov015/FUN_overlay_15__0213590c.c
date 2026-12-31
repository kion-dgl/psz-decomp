// FUN_overlay_15__0213590c - readable. matched: src/ov015/FUN_overlay_15__0213590c.c
/* Set OAM semi-transparent/mode bits and 4-bit palette index on sprite entries. */
#define OV_SELF_0213590C
#include "psz_ov015_b.h"

void WifiPlayB_SetSpriteBlendAndPal(WifiPlayB_0213590C_Obj *p, int index, unsigned int a, unsigned int b) {
    WifiPlayB_0213590C_SpriteRec *records = p->records;
    if (index >= 0)
        WifiPlayB_0213590C_set_one(&records[index], a, b);
    else {
        int i;
        for (i = 0; i < p->count; i++)
            WifiPlayB_0213590C_set_one(&records[i], a, b);
    }
}
