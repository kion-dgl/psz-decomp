// FUN_overlay_4__0212c62c - readable. matched: src/ov004/FUN_overlay_4__0212c62c.c
/* Destroy and free the party member menu singleton and clear its global slot. */
#define OV_SELF_0212C62C
#include "psz_ov004.h"

void FieldHud_PartyMenuDestroy(void)
{
    void *panel = g_FieldHud_PartyMenuGlobal.panel;

    if (panel) {
        if (panel) {
            FieldHud_PartyMenuDtor(panel);
            psz_delete(panel);
        }
        g_FieldHud_PartyMenuGlobal.panel = 0;
    }
}
