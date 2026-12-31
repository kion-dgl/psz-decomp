// FUN_overlay_7__0211e750 - readable. matched: src/ov007/FUN_overlay_7__0211e750.c
/* Run cleanup hook, destroy owned view via vtable slot 5, reset descriptor pair, and clear flag. */
#define OV_SELF_0211E750
#include "psz_ov007.h"

void ResultScreen_ReleaseSubState(char *sub_state)
{
    void *active_view;

    ResultScreen_RunCleanupHook(OV_S32_AT(sub_state, 0));
    active_view = OV_VPTR_AT(sub_state, 4);
    if (active_view) {
        if (active_view)
            OV_VCALL0_VOID(active_view, 5);
        OV_VPTR_AT(sub_state, 4) = 0;
    }
    G8PairSlot_Copy8(sub_state + 8, g_ResultScreen_EmptyEventDesc);
    OV_S32_AT(sub_state, 16) = 0;
}
