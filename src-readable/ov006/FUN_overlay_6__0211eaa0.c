// FUN_overlay_6__0211eaa0 - readable. matched: src/ov006/FUN_overlay_6__0211eaa0.c
/* Destroy the nine embedded credits line elements and return the roll pointer. */
#define OV_SELF_0211EAA0
#include "psz_ov006.h"

void *EndingCredits_RollDtor(unsigned char *roll)
{
    crt_destroy_array(roll + 8, OV006_LINE_COUNT, OV006_LINE_STRIDE,
                      OV_PTR(Ov006DtorFn, OV_UINT(g_EndingCredits_LineDtorThumb)));
    return roll;
}
