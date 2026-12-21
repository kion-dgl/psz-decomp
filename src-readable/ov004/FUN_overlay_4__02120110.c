// FUN_overlay_4__02120110 - readable. matched: src/ov004/FUN_overlay_4__02120110.c
/* Return whether all three action palette 2D resource handles are loaded. */
#define OV_SELF_02120110
#include "psz_ov004.h"

int FieldHud_PaletteIsResReady(unsigned int *object)
{
    return object[1]!=0xffffffffu && object[2]!=0xffffffffu && object[3]!=0xffffffffu;
}
