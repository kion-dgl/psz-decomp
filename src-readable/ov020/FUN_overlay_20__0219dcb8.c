// FUN_overlay_20__0219dcb8 - readable. matched: src/ov020/FUN_overlay_20__0219dcb8.c
/* Free the stomp/bite AI state instance. */
#define OV_SELF_0219DCB8
#include "psz_ov020.h"

char *BossReyburn_StompBiteDeletingDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
