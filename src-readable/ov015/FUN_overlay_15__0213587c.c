// FUN_overlay_15__0213587c - readable. matched: src/ov015/FUN_overlay_15__0213587c.c
/* Return pointer to the indexed 8-byte OAM attribute record of a sprite. */
#define OV_SELF_0213587C
#include "psz_ov015_b.h"

void *WifiPlayB_GetSpriteOamEntry(char *self, unsigned int index) {
    return *OV015B_CPPPTR((self+8))+8*index;
}
