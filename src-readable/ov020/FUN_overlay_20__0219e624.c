// FUN_overlay_20__0219e624 - readable. matched: src/ov020/FUN_overlay_20__0219e624.c
/* Free the flinch AI state instance. */
#define OV_SELF_0219E624
#include "psz_ov020.h"

char *BossReyburn_FlinchDeletingDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
