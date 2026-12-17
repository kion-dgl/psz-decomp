// FUN_overlay_4__02128288 - readable. matched: src/ov004/FUN_overlay_4__02128288.c
/* Invoke the current technique menu state handler through its member-function table. */
#define OV_SELF_02128288
#include "psz_ov004.h"

#ifdef __cplusplus
extern "C" {
#endif

void FieldHud_TechMenuDispatchState(FieldHudTechScope *menu)
{
    if (g_FieldHud_TechStateHandlers[menu->state])
        (menu->*g_FieldHud_TechStateHandlers[menu->state])();
}

#ifdef __cplusplus
}
#endif
