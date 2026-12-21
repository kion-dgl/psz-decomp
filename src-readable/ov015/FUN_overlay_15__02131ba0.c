// FUN_overlay_15__02131ba0 - readable. matched: src/ov015/FUN_overlay_15__02131ba0.c
/* Return the status byte (0xff = empty) of NVRAM connection slot index. */
#define OV_SELF_02131BA0
#include "psz_ov015_b.h"

unsigned int WifiPlayB_GetProfileSlotStatus(unsigned int index) {
    char *object=g_WifiPlayB_NvramCtx;
    return *OV_U8PTR((object+ 231+256*index));
}
