// FUN_overlay_22__0219f5cc - readable. matched: src/ov022/FUN_overlay_22__0219f5cc.c
/* Update all active boss projectiles and despawn any whose active flag cleared. */
#define OV_SELF_0219F5CC
#include "psz_ov022.h"

void BossMech_ProjMgrUpdateAll(void *payload)
{
    int slot_idx;
    if (g_BossMech_ProjMgrSingleton && payload) {
        for (slot_idx = 0; slot_idx < BOSSMECH_PROJ_POOL_CAP; slot_idx++) {
            int *proj = g_BossMech_ProjMgrSingleton[slot_idx];
            if (proj)
                BOSSMECH_VCALL1_PTR(proj, 0, payload);
        }
        for (slot_idx = 0; slot_idx < BOSSMECH_PROJ_POOL_CAP; slot_idx++) {
            int *proj = g_BossMech_ProjMgrSingleton[slot_idx];
            if (proj && proj[1] == 1) {
                BossMech_ProjMgrDespawn(payload, OV_U32(proj[5]));
                g_BossMech_ProjMgrSingleton[slot_idx] = 0;
            }
        }
    }
}
