// FUN_overlay_22__0219ad48 - readable. matched: src/ov022/FUN_overlay_22__0219ad48.c
/* Return nonzero if this sub-actor currently holds an allocated collider slot. */
#define OV_SELF_0219AD48
#include "psz_ov022.h"

int BossMech_SubHasCollider(unsigned int *p)
{
    return p[21]!=g_InvalidColliderSlot;
}
