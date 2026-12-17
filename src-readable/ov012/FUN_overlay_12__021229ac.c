// FUN_overlay_12__021229ac - readable. matched: src/ov012/FUN_overlay_12__021229ac.c
/* Destroy the embedded BG layer holder, run base dtor, and free memory. */
#define OV_SELF_021229AC
#define OV012A_V_UIV6_TOUCHMENUBASEDTOR_1
#include "psz_ov012_a.h"

char *CityFacA_TouchFacilityDtorDel(char *self)
{
    UiV6_TouchMenuBaseDtor(self+ 4);
    CityFacA_ScreenBaseNoOpDtor(self);
    psz_delete(self);
    return self;
}
