// FUN_overlay_19__02198438 - readable. matched: src/ov019/FUN_overlay_19__02198438.c
/* Insert a sub-object into the first free Dark Falz slot, assign a generation handle, and call its attach hook. */
#define OV_SELF_02198438
#include "psz_ov019.h"

#ifdef __cplusplus
extern "C" {
struct BossDarkFalzSubObjPool {
    unsigned int pad[54];
    BossDarkFalzSubObjAttachIf *slots[DF_SUBOBJ_MAX_SLOTS];
    unsigned int counter;
};

int BossDarkFalz_AddSubObj(BossDarkFalzSubObjPool *actor, BossDarkFalzSubObjAttachIf *sub_obj)
{
    if (!sub_obj)
        return 0;
    for (int slot_idx = 0; slot_idx < DF_SUBOBJ_MAX_SLOTS; slot_idx++) {
        if (actor->slots[slot_idx] == 0) {
            actor->slots[slot_idx] = sub_obj;
            actor->counter++;
            unsigned int handle = (actor->counter << 8) + OV_U32(slot_idx);
            sub_obj->handle = handle;
            sub_obj->attach(actor);
            return OV_S32(handle);
        }
    }
    return -1;
}
}
#endif
