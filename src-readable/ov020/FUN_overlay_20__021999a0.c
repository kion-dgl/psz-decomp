// FUN_overlay_20__021999a0 - readable. matched: src/ov020/FUN_overlay_20__021999a0.c
/* Release action sequences, destroy all 20 AI state objects, and free the AI host. */
#define OV_SELF_021999A0
#define OV020_WITH_STATE_DTOR
#include "psz_ov020.h"

void *BossReyburn_AiHostDeletingDtor(void *host_obj)
{
    int seq_idx;
    OV_VPTR_AT(host_obj, 0) = g_BossReyburn_AiHostVtable;
    if (OV_PTR_AT(BossReyburnHostBufEntry *, host_obj, 284)) {
        for (seq_idx = 0; seq_idx < OV_S32_AT(host_obj, 288); seq_idx++) {
            if (OV_PTR_AT(BossReyburnHostBufEntry *, host_obj, 284)[seq_idx].pointer) {
                psz_delete_buf(OV_PTR_AT(BossReyburnHostBufEntry *, host_obj, 284)[seq_idx].pointer);
                OV_PTR_AT(BossReyburnHostBufEntry *, host_obj, 284)[seq_idx].pointer = 0;
            }
        }
        if (OV_PTR_AT(BossReyburnHostBufEntry *, host_obj, 284)) {
            psz_delete_buf(OV_PTR_AT(BossReyburnHostBufEntry *, host_obj, 284));
            OV_PTR_AT(BossReyburnHostBufEntry *, host_obj, 284) = 0;
        }
    }
    if (OV_VPTR_AT(host_obj, 204)) { BossReyburn_DestroyStateObj(OV020_PTR_STATE_OBJ(OV_VPTR_AT(host_obj, 204))); OV_VPTR_AT(host_obj, 204) = 0; }
    if (OV_VPTR_AT(host_obj, 208)) { BossReyburn_DestroyStateObj(OV020_PTR_STATE_OBJ(OV_VPTR_AT(host_obj, 208))); OV_VPTR_AT(host_obj, 208) = 0; }
    if (OV_VPTR_AT(host_obj, 212)) { BossReyburn_DestroyStateObj(OV020_PTR_STATE_OBJ(OV_VPTR_AT(host_obj, 212))); OV_VPTR_AT(host_obj, 212) = 0; }
    if (OV_VPTR_AT(host_obj, 216)) { BossReyburn_DestroyStateObj(OV020_PTR_STATE_OBJ(OV_VPTR_AT(host_obj, 216))); OV_VPTR_AT(host_obj, 216) = 0; }
    if (OV_VPTR_AT(host_obj, 220)) { BossReyburn_DestroyStateObj(OV020_PTR_STATE_OBJ(OV_VPTR_AT(host_obj, 220))); OV_VPTR_AT(host_obj, 220) = 0; }
    if (OV_VPTR_AT(host_obj, 224)) { BossReyburn_DestroyStateObj(OV020_PTR_STATE_OBJ(OV_VPTR_AT(host_obj, 224))); OV_VPTR_AT(host_obj, 224) = 0; }
    if (OV_VPTR_AT(host_obj, 228)) { BossReyburn_DestroyStateObj(OV020_PTR_STATE_OBJ(OV_VPTR_AT(host_obj, 228))); OV_VPTR_AT(host_obj, 228) = 0; }
    if (OV_VPTR_AT(host_obj, 232)) { BossReyburn_DestroyStateObj(OV020_PTR_STATE_OBJ(OV_VPTR_AT(host_obj, 232))); OV_VPTR_AT(host_obj, 232) = 0; }
    if (OV_VPTR_AT(host_obj, 236)) { BossReyburn_DestroyStateObj(OV020_PTR_STATE_OBJ(OV_VPTR_AT(host_obj, 236))); OV_VPTR_AT(host_obj, 236) = 0; }
    if (OV_VPTR_AT(host_obj, 240)) { BossReyburn_DestroyStateObj(OV020_PTR_STATE_OBJ(OV_VPTR_AT(host_obj, 240))); OV_VPTR_AT(host_obj, 240) = 0; }
    if (OV_VPTR_AT(host_obj, 244)) { BossReyburn_DestroyStateObj(OV020_PTR_STATE_OBJ(OV_VPTR_AT(host_obj, 244))); OV_VPTR_AT(host_obj, 244) = 0; }
    if (OV_VPTR_AT(host_obj, 248)) { BossReyburn_DestroyStateObj(OV020_PTR_STATE_OBJ(OV_VPTR_AT(host_obj, 248))); OV_VPTR_AT(host_obj, 248) = 0; }
    if (OV_VPTR_AT(host_obj, 252)) { BossReyburn_DestroyStateObj(OV020_PTR_STATE_OBJ(OV_VPTR_AT(host_obj, 252))); OV_VPTR_AT(host_obj, 252) = 0; }
    if (OV_VPTR_AT(host_obj, 256)) { BossReyburn_DestroyStateObj(OV020_PTR_STATE_OBJ(OV_VPTR_AT(host_obj, 256))); OV_VPTR_AT(host_obj, 256) = 0; }
    if (OV_VPTR_AT(host_obj, 260)) { BossReyburn_DestroyStateObj(OV020_PTR_STATE_OBJ(OV_VPTR_AT(host_obj, 260))); OV_VPTR_AT(host_obj, 260) = 0; }
    if (OV_VPTR_AT(host_obj, 264)) { BossReyburn_DestroyStateObj(OV020_PTR_STATE_OBJ(OV_VPTR_AT(host_obj, 264))); OV_VPTR_AT(host_obj, 264) = 0; }
    if (OV_VPTR_AT(host_obj, 268)) { BossReyburn_DestroyStateObj(OV020_PTR_STATE_OBJ(OV_VPTR_AT(host_obj, 268))); OV_VPTR_AT(host_obj, 268) = 0; }
    if (OV_VPTR_AT(host_obj, 272)) { BossReyburn_DestroyStateObj(OV020_PTR_STATE_OBJ(OV_VPTR_AT(host_obj, 272))); OV_VPTR_AT(host_obj, 272) = 0; }
    if (OV_VPTR_AT(host_obj, 276)) { BossReyburn_DestroyStateObj(OV020_PTR_STATE_OBJ(OV_VPTR_AT(host_obj, 276))); OV_VPTR_AT(host_obj, 276) = 0; }
    if (OV_VPTR_AT(host_obj, 280)) { BossReyburn_DestroyStateObj(OV020_PTR_STATE_OBJ(OV_VPTR_AT(host_obj, 280))); OV_VPTR_AT(host_obj, 280) = 0; }
    StageStateHost_DtorB(host_obj);
    psz_delete(host_obj);
    return host_obj;
}
