// FUN_overlay_4__0212c6a0 - readable. matched: src/ov004/FUN_overlay_4__0212c6a0.c
/* Dispatch the party menu state handler and refresh the HUD text overlay when active. */
#define OV_SELF_0212C6A0
#include "psz_ov004.h"

void FieldHud_PartyMenuTick(unsigned int *p)
{
    FieldHud_PartyMenuDispatchState(p);
    if ((int)p[3]>=3) {
        void *owner=HudTextOverlay_GetInstance();
        if (owner)FieldHud_RenderOverlay(owner);
    }
}
