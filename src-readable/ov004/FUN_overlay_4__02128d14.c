// FUN_overlay_4__02128d14 - readable. matched: src/ov004/FUN_overlay_4__02128d14.c
/* Invoke the current save menu state handler through its member-function table. */
#define OV_SELF_02128D14
#include "psz_ov004.h"

#ifdef __cplusplus
extern "C" {
#endif

void FieldHud_SaveMenuDispatchState(FieldHudSaveScope *menu)
{
    if (g_FieldHud_SaveStateHandlers[menu->state])
        (menu->*g_FieldHud_SaveStateHandlers[menu->state])();
}

#ifdef __cplusplus
}
#endif
