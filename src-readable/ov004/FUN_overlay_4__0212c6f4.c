// FUN_overlay_4__0212c6f4 - readable. matched: src/ov004/FUN_overlay_4__0212c6f4.c
/* Clear VRAM, start async BG layer load for the party menu, and enter state 1. */
#define OV_SELF_0212C6F4
#include "psz_ov004.h"

void FieldHud_PartyMenuStartBgLoad(void **p)
{
    if (p[1]) {
        G2dBgLayer_ClearVramIfReady(p[1]);
        G2dBgLayer_LoadAsync(p[1], OV_VPTR(g_FieldHud_PartyMenuBgPath), 7, 3, 5);
        FieldHud_PartyMenuSetState(p, 1);
    }
}
