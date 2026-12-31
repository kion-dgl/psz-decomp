// FUN_overlay_4__0211f54c - readable. matched: src/ov004/FUN_overlay_4__0211f54c.c
/* Delete and clear the secondary field HUD sub-panel singleton when present. */
#define OV_SELF_0211F54C
#include "psz_ov004.h"

#ifdef __cplusplus
extern "C" {
#endif

void FieldHud_SubPanelDestroy(void)
{
    if (g_FieldHud_SubPanelInst) {
        if (g_FieldHud_SubPanelInst) {
            delete g_FieldHud_SubPanelInst;
            g_FieldHud_SubPanelInst = 0;
        }
    }
}

#ifdef __cplusplus
}
#endif
