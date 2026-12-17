// FUN_overlay_19__0219848c - readable. matched: src/ov019/FUN_overlay_19__0219848c.c
/* Resolve a Dark Falz sub-object pointer by its handle, validating slot bounds and generation. */
#define OV_SELF_0219848C
#include "psz_ov019.h"

void *BossDarkFalz_FindSubObjByHandle(BossDarkFalzActor *actor, unsigned int handle)
{
    int slot_idx = OV_U8(handle);
    unsigned int *sub_obj;

    if (slot_idx >= DF_SUBOBJ_MAX_SLOTS)
        return 0;
    sub_obj = OV_PTR(unsigned int *, actor->sub_objects[slot_idx]);
    if (!sub_obj)
        return 0;
    if (handle != sub_obj[1])
        return 0;
    return sub_obj;
}
