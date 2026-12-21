// FUN_overlay_6__0211ef70 - readable. matched: src/ov006/FUN_overlay_6__0211ef70.c
/* Script command: parse the first argument and update visibility bits on actor, Mag, and companion. */
#include "psz_ov006.h"

void EndingCredits_CmdSetVisible(char *script)
{
    char *node = OV_PTR_AT(char *, OV_PTR_AT(char *, script, 672), 752);

    if (node) {
        node = OV_PTR_AT(char *, node, 140);
        if (node) {
            if (G10_Atoi(script + 96) == 1)
                OV_U32_AT(node, 24) |= 1;
            else
                OV_U32_AT(node, 24) &= ~1U;
        }
    }
    node = OV_PTR_AT(char *, OV_PTR_AT(char *, script, 672), 880);
    if (node)
        G9WeaponObj_SetVisibility(node, G10_Atoi(script + 96));
    node = OV_PTR_AT(char *, OV_PTR_AT(char *, script, 672), 884);
    if (node) {
        if (G10_Atoi(script + 96))
            OV_U32_AT(node, 228) &= ~1U;
        else
            OV_U32_AT(node, 228) |= 1;
    }
}
