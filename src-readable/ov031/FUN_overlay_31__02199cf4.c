// FUN_overlay_31__02199cf4 - readable. matched: src/ov031/FUN_overlay_31__02199cf4.c
/* Periodically spawn or reposition the phase-2 enraged aura effect on the Blade. */
#define OV_SELF_02199CF4
#include "psz_ov031.h"

void BossMother_BladeUpdateEnragedAura(BossMotherBladeActor *blade)
{
    unsigned int is_enraged = 1;

    if (!(blade->phase_flags & 1))
        is_enraged = 0;
    if (is_enraged == 1) {
        unsigned int expired;
        blade->aura_timer -= 4096u;
        expired = (g_BossMother_ZeroFx >= OV_S32(blade->aura_timer));
        if (expired) {
            int slot;
            blade->aura_timer += OV_U32(g_BossMother_BladeParams[1]);
            slot = HandleTable_FindFreeSlot(blade);
            if (slot != BOSS_MOTHER_HANDLE_NONE) {
                int req[25];
                void *fx_obj;
                G10_ProjDescInit(req);
                OV_PTR_AT(BossMotherVec3, req, 8 * 4) = blade->pos;
                OV_PTR(unsigned short *, req)[29] = blade->yaw;
                OV_PTR_AT(BossMotherVec3, req, 11 * 4) = g_BossMother_EnragedAuraScale;
                req[22] = blade->actor_id;
                req[21] = 29;
                fx_obj = G10_ProjSpawnObject(req, 0, 4);
                blade->aura_handle = HandleTable_BindSlot(blade, fx_obj, slot, 0);
            }
        } else {
            char *fx_obj = HandleTable_ResolveObject(blade, blade->aura_handle);
            if (fx_obj) {
                OV_PTR_AT(BossMotherVec3, fx_obj, 0x5c) = blade->pos;
                OV_U16_AT(fx_obj, 0x6a) = blade->yaw;
                EffectNode_RefreshTransform(fx_obj);
            }
        }
    }
}
