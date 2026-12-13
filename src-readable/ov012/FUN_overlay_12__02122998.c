// FUN_overlay_12__02122998 - readable. matched: src/ov012/FUN_overlay_12__02122998.c
/* Destroy the embedded BG layer holder and run the base screen destructor. */
#define OV_SELF_02122998
#define OV012A_V_UIV6_TOUCHMENUBASEDTOR_1
#include "psz_ov012_a.h"

char *CityFacA_TouchFacilityDtorBase(char *self)
{
    UiV6_TouchMenuBaseDtor(self+ 4);
    CityFacA_ScreenBaseNoOpDtor(self);
    return self;
}
