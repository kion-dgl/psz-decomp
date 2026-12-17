// FUN_overlay_15__02130fe0 - readable. matched: src/ov015/FUN_overlay_15__02130fe0.c
/* Mark the palette shadow buffer dirty for the next VBlank transfer. */
#define OV_SELF_02130FE0
#include "psz_ov015_b.h"

unsigned int WifiPlayB_MarkPalBufferDirty(void) {
    char *object=g_WifiPlayB_PalMgr;
    object[0x604]=1;
    return 0x604;
}
