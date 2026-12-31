// FUN_overlay_15__02135888 - readable. matched: src/ov015/FUN_overlay_15__02135888.c
/* Set OAM OBJ mode and optional affine parameter index on one or all entries. */
#define OV_SELF_02135888
#include "psz_ov015_b.h"

void WifiPlayB_SetSpriteObjMode(WifiPlayB_02135888_Obj *p, int index, unsigned int mode, unsigned int arg) {
    int i;
    WifiPlayB_02135888_Rec *records = p->records;
    if (index >= 0) {
        if (mode != 0x100 && mode != 0x300)
            records[index].a = (records[index].a & 0xc1fffcff) | mode;
        else
            records[index].a = (records[index].a & 0xc1fffcff) | mode | (arg << 25);
    } else {
        for (i = 0; i < p->count; i++) {
            if (mode != 0x100 && mode != 0x300)
                records->a = (records->a & 0xc1fffcff) | mode;
            else
                records->a = (records->a & 0xc1fffcff) | mode | (arg << 25);
            records++;
        }
    }
}
