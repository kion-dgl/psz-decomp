// FUN_overlay_15__02131064 - readable. matched: src/ov015/FUN_overlay_15__02131064.c
/* Schedule a 32-byte single palette slot transfer into main BG palette RAM. */
#define OV_SELF_02131064
#include "psz_ov015_b.h"

void WifiPlayB_QueuePalSlotTransfer(char *source, unsigned int sourceIndex, unsigned int destIndex) {
    unsigned int *g=g_WifiPlayB_PalMgr;
    g[1]=OV_U32((source+(sourceIndex<<5)));
    g[2]=0x05000000+(destIndex<<5);
    WifiPlayB_SpawnTask(1, OV_VPTR(g_WifiPlayB_PalSlotCopyThumbAddr), 0, 120);
}
