// FUN_overlay_4__0212b084 - readable. matched: src/ov004/FUN_overlay_4__0212b084.c
/* Destroy and free the target HUD singleton and clear its global slot. */
#define OV_SELF_0212B084
#include "psz_ov004.h"

void FieldHud_TargetHudDestroy(void)
{
    void *panel = g_FieldHud_TargetHudGlobal.panel;

    if (panel) {
        if (panel) {
            FieldHud_TargetHudDtor(panel);
            psz_delete(panel);
        }
        g_FieldHud_TargetHudGlobal.panel = 0;
    }
}
