// FUN_overlay_6__021201a0 - readable. matched: src/ov006/FUN_overlay_6__021201a0.c
/* Update visibility flags on the active actor model, Mag holder, and companion object. */
#define OV_SELF_021201A0
#include "psz_ov006.h"

void EndingCredits_SetVisibility(char *ctrl, int model_vis, int mag_vis, int companion_vis)
{
    char *node = OV_PTR_AT(char *, ctrl, 752);

    if (node) {
        node = OV_PTR_AT(char *, node, 140);
        if (node) {
            if (model_vis == 1)
                OV_U32_AT(node, 24) |= 1;
            else
                OV_U32_AT(node, 24) &= ~1U;
        }
    }
    node = OV_PTR_AT(char *, ctrl, 880);
    if (node)
        G9WeaponObj_SetVisibility(node, mag_vis);
    node = OV_PTR_AT(char *, ctrl, 884);
    if (node) {
        if (companion_vis)
            OV_U32_AT(node, 228) &= ~1U;
        else
            OV_U32_AT(node, 228) |= 1;
    }
}
