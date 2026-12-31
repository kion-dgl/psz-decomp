// FUN_overlay_9__0211e6c0 - readable. matched: src/ov009/FUN_overlay_9__0211e6c0.c
/* Query whether the global option-menu readiness context allows a state transition. */
#define OV_SELF_0211E6C0
#include "psz_ov009.h"

int OptionMenu_IsStateReady(void)
{
    return OptionMenu_CheckReadyState(OV_VPTR(OV_U32(g_OptionMenu_ReadyContext)));
}
