// FUN_overlay_4__0211f108 - readable. matched: src/ov004/FUN_overlay_4__0211f108.c
/* Run base teardown on an embedded party status bar slot without freeing it. */
#define OV_SELF_0211F108
#include "psz_ov004.h"

char *FieldHud_PartyBarSlotDtor(char *self)
{
    TaskMgrBase_Dtor(self);
    return self;
}
