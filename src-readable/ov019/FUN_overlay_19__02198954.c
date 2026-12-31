// FUN_overlay_19__02198954 - readable. matched: src/ov019/FUN_overlay_19__02198954.c
/* Return 1 if Dark Falz's AI controller currently has its airborne flag set. */
#define OV_SELF_02198954
#include "psz_ov019.h"

int BossDarkFalz_IsAirborne(void **actor_words)
{
    char *ai_ctrl = OV_CPTR(actor_words[4]);
    return OV_U32_AT(ai_ctrl, 0x90) == 1;
}
