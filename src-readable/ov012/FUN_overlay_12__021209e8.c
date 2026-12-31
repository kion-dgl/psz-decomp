// FUN_overlay_12__021209e8 - readable. matched: src/ov012/FUN_overlay_12__021209e8.c
/* Free a base city facility screen instance. */
#define OV_SELF_021209E8
#include "psz_ov012_a.h"

char *CityFacA_ScreenBaseDtorDel(char *self)
{
    psz_delete(self);
    return self;
}
