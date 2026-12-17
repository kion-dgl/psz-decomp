// FUN_overlay_20__0219a9fc - readable. matched: src/ov020/FUN_overlay_20__0219a9fc.c
/* Free the intro fly-in AI state instance. */
#define OV_SELF_0219A9FC
#include "psz_ov020.h"

char *BossReyburn_IntroFlyDeletingDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
