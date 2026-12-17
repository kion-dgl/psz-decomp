// FUN_overlay_4__0211f114 - readable. matched: src/ov004/FUN_overlay_4__0211f114.c
/* Run base teardown on a party status bar slot and free it via secondary heap. */
#define OV_SELF_0211F114
#include "psz_ov004.h"

char *FieldHud_PartyBarSlotDelete(char *self)
{
    TaskMgrBase_Dtor(self);
    psz_free_secondary(self);
    return self;
}
