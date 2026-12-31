// FUN_overlay_15__02135298 - readable. matched: src/ov015/FUN_overlay_15__02135298.c
/* Handle handshake ACK (189) and advance packet sequence on ACK (16). */
#define OV_SELF_02135298
#include "psz_ov015_b.h"

void WifiPlayB_SessionProcessRxFrames(void) {
    int i;
    for (i = 0; i < 16; i++) {
        if ((OV_U32PTR((g_WifiPlayB_SessionCtx + 520)))[i]) {
            unsigned short *slot = OV_U16PTR((g_WifiPlayB_SessionCtx + 256 + OV_U32(i) * 68));
            if (i == 1) {
                if (g_WifiPlayB_SessionCtx[0xa93] == 1) {
                    if (*slot != 16)
                        return;
                    (*OV_U32PTR((g_WifiPlayB_SessionCtx + 2708)))++;
                    if (!(*OV_U32PTR((g_WifiPlayB_SessionCtx + 2708)) & 1)) {
                        (*OV_U16PTR((g_WifiPlayB_SessionCtx + 512)))++;
                        if (*OV_U16PTR((g_WifiPlayB_SessionCtx + 512)) >= 36)
                            *OV_U16PTR((g_WifiPlayB_SessionCtx + 512)) = 0;
                    }
                } else {
                    *OV_U16PTR((g_WifiPlayB_SessionCtx + 514)) = 188;
                    if (*slot == 189) {
                        g_WifiPlayB_SessionCtx[0xa93] = 1;
                        *OV_U16PTR((g_WifiPlayB_SessionCtx + 512)) = 0;
                        *OV_U32PTR((g_WifiPlayB_SessionCtx + 2708)) = 0;
                    }
                }
            }
        }
    }
}
