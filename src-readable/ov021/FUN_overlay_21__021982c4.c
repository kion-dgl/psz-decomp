// FUN_overlay_21__021982c4 - readable. matched: src/ov021/FUN_overlay_21__021982c4.c
/* Destroy Octo Diablo actor resources and free the actor allocation. */
#define OV_SELF_021982C4
#include "psz_ov021.h"

#ifdef __cplusplus
extern "C" {
#endif
void *BossOctoDiablo_DeletingDtor(char *actor)
{
    int idx;
    int invalid_id;
    char *prop_mgr;

    OV_VPTR_AT(actor, 0) = g_BossOctoDiablo_ActorVtable;
    if (OV_S32_AT(actor, 0x27c) != -1) {
        FieldHandleTable_ReleaseEntry(actor, OV_S32_AT(actor, 0x27c));
        OV_S32_AT(actor, 0x27c) = -1;
    }
    if (OV_S32_AT(actor, 0x278) != -1) {
        ColliderPool_ReleaseSlot(actor, OV_S32_AT(actor, 0x278));
        OV_S32_AT(actor, 0x278) = -1;
    }
    idx = 0;
    invalid_id = g_BossOctoDiablo_InvalidHandleId;
    for (; idx < 10; idx++)
        if (invalid_id != OV021_S32_STRIDE(actor, idx, 4, 0x118))
            OV021_S32_STRIDE(actor, idx, 4, 0x118) = invalid_id;

    for (idx = 0; idx < 5; idx++) {
        if (OV021_S32_STRIDE(actor, idx, 0x34, 0x19c) != -1)
            FieldHandleTable_ReleaseEntry(actor, OV021_S32_STRIDE(actor, idx, 0x34, 0x19c));
        if (OV021_S32_STRIDE(actor, idx, 0x34, 0x198) != -1)
            ColliderPool_ReleaseSlot(actor, OV021_S32_STRIDE(actor, idx, 0x34, 0x198));
        BossOctoDiablo_InkTrailReset(OV_OFF_PTR(OV_OFF_PTR(actor, 0x174), idx * 0x34));
    }
    prop_mgr = g_BossOctoDiablo_FieldPropMgr;
    if (prop_mgr) {
        OV_PTR(BossOctoPlayer46 *, prop_mgr)->v46();
        OV_U32_AT(prop_mgr, 0xf8) &= ~2u;
    }
    if (OV_VPTR_AT(actor, 0xec)) {
        crt_delete_array(OV_VPTR_AT(actor, 0xec), 0xbc, 8, OV021_DTOR_CB(BossOctoDiablo_TentacleDtor));
        OV_VPTR_AT(actor, 0xec) = 0;
    }
    StageActor_BaseDtorV5(actor);
    psz_delete(actor);
    return actor;
}
#ifdef __cplusplus
}
#endif
