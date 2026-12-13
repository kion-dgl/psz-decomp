// FUN_overlay_10__0211ef10 - readable. matched: src/ov010/FUN_overlay_10__0211ef10.c
/* Return the software keyboard's completion status (0=editing, 1=confirmed, 2=cancelled). */
#define OV_SELF_0211EF10
#include "psz_ov010.h"

unsigned int WifiMenu_Kb_GetFinishStatus(char *kb)
{
    return OV_U32_AT(kb, 168);
}
