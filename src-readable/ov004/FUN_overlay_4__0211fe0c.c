// FUN_overlay_4__0211fe0c - readable. matched: src/ov004/FUN_overlay_4__0211fe0c.c
/* Check whether an action palette slot is available, resetting transient states. */
#define OV_SELF_0211FE0C
#include "psz_ov004.h"

int FieldHud_PaletteGetSlotState(unsigned int *object)
{
    if(object[7]==1) return 0;
    if(object[7]) {object[7]=0;object[5]=0;object[6]=0;}
    return 1;
}
