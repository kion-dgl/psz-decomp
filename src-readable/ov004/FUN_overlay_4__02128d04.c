// FUN_overlay_4__02128d04 - readable. matched: src/ov004/FUN_overlay_4__02128d04.c
/* Dispatch the active save menu state handler and draw the character summary overlay. */
#define OV_SELF_02128D04
#include "psz_ov004.h"

void FieldHud_SaveMenuTick(void *self){FieldHud_SaveMenuDispatchState(self);FieldHud_SaveMenuDrawSummary(self);}
