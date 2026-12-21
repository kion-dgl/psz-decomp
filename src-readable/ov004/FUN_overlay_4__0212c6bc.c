// FUN_overlay_4__0212c6bc - readable. matched: src/ov004/FUN_overlay_4__0212c6bc.c
/* Invoke the current party menu state handler (0..6) through its member-function table. */
#define OV_SELF_0212C6BC
#include "psz_ov004.h"

#ifdef __cplusplus
extern "C" {
#endif

void FieldHud_PartyMenuDispatchState(FieldHudPartyMenuScope *menu)
{
    if (menu->state < 0 || menu->state >= 7)
        return;
    if (g_FieldHud_PartyMenuStateHandlers[menu->state])
        (menu->*g_FieldHud_PartyMenuStateHandlers[menu->state])();
}

#ifdef __cplusplus
}
#endif
