// FUN_overlay_4__0212c608 - readable. matched: src/ov004/FUN_overlay_4__0212c608.c
/* Lazily allocate and construct the party member menu singleton. */
#define OV_SELF_0212C608
#include "psz_ov004.h"

void FieldHud_PartyMenuCreate(void)
{
    if (!g_FieldHud_PartyMenuGlobal.panel) {
        void *panel = psz_new(52);
        if (panel)
            panel = FieldHud_PartyMenuCtor(panel);
        g_FieldHud_PartyMenuGlobal.panel = panel;
    }
}
