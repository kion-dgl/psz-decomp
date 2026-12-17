// FUN_overlay_20__0219e5e4 - readable. matched: src/ov020/FUN_overlay_20__0219e5e4.c
/* Free the turn-to-target AI state instance. */
#define OV_SELF_0219E5E4
#include "psz_ov020.h"

char *BossReyburn_TurnToTargetDeletingDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
