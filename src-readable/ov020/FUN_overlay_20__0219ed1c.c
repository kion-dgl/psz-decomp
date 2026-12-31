// FUN_overlay_20__0219ed1c - readable. matched: src/ov020/FUN_overlay_20__0219ed1c.c
/* Free the tail-whip AI state instance. */
#define OV_SELF_0219ED1C
#include "psz_ov020.h"

char *BossReyburn_TailWhipDeletingDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
