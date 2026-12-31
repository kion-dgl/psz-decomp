// FUN_overlay_15__021362f8 - readable. matched: src/ov015/FUN_overlay_15__021362f8.c
/* Invoke the canvas vtable fill method to clear the surface to a color index. */
#define OV_SELF_021362F8
#include "psz_ov015_b.h"

unsigned int WifiPlayB_ClearTextCanvas(char *self, unsigned int arg) {
    unsigned int (**table)(void *, unsigned int)=*(unsigned int (***)(void *, unsigned int))(self+20);
    return table[1](self, arg);
}
