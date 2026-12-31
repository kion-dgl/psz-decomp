// FUN_overlay_15__02135504 - readable. matched: src/ov015/FUN_overlay_15__02135504.c
/* Submit an asynchronous CARD ROM read using the file descriptor base offset. */
#define OV_SELF_02135504
#include "psz_ov015_b.h"

int WifiPlayB_ReadRomAsync(unsigned int *p, void *data, unsigned int offset, unsigned int size) {
    CARD_ReadRomAsyncCore(-1, offset + p[10], data, size, OV_VPTR(WifiPlayB_RomReadAsyncCallback), p, 1);
    return 6;
}
