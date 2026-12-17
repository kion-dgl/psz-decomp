// FUN_overlay_19__021984b4 - readable. matched: src/ov019/FUN_overlay_19__021984b4.c
/* Notify, delete, and clear a Dark Falz sub-object identified by its handle. */
#define OV_SELF_021984B4
#include "psz_ov019.h"

#ifdef __cplusplus
extern "C" {
struct BossDarkFalzSubObjTable {
    int pad[54];
    BossDarkFalzSubObjDeleteIf *slots[DF_SUBOBJ_MAX_SLOTS];
};

void BossDarkFalz_RemoveSubObjByHandle(BossDarkFalzSubObjTable *actor, int handle)
{
    int slot_idx = OV_U8(handle);

    if (slot_idx < DF_SUBOBJ_MAX_SLOTS) {
        if (actor->slots[slot_idx] && handle == actor->slots[slot_idx]->handle) {
            actor->slots[slot_idx]->onRemove(actor);
            if (actor->slots[slot_idx]) {
                delete actor->slots[slot_idx];
                actor->slots[slot_idx] = 0;
            }
        }
    }
}
}
#endif
