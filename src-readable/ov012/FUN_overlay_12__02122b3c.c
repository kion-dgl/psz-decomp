// FUN_overlay_12__02122b3c - readable. matched: src/ov012/FUN_overlay_12__02122b3c.c
/* Destroy the bank screen BG layer holder, run base dtor, and free memory. */
#define OV_SELF_02122B3C
#define OV012A_V_UIV6_TOUCHMENUBASEDTOR_1
#include "psz_ov012_a.h"

char *CityFacA_BankScreenDtorDel(char *self)
{
    UiV6_TouchMenuBaseDtor(self+ 4);
    CityFacA_ScreenBaseNoOpDtor(self);
    psz_delete(self);
    return self;
}
