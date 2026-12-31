// FUN_overlay_22__0219a05c - readable. matched: src/ov022/FUN_overlay_22__0219a05c.c
/* Show or hide this sub-actor's model part slot on the owning enemy actor. */
#define OV_SELF_0219A05C
#include "psz_ov022.h"

unsigned int BossMech_SubSetVisible(void **self,unsigned int value)
{
    return ModelPartList_SetPartVisible(self[1],*OV_PTR(unsigned int *, self[3]),value);
}
