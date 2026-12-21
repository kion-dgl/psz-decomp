// FUN_overlay_4__02124a2c - readable. matched: src/ov004/FUN_overlay_4__02124a2c.c
/* Save the current equip menu state and transition to the requested sub-state. */
#define OV_SELF_02124A2C
#include "psz_ov004.h"

int FieldHud_EquipMenuEnterSubState(unsigned int *p, int mode)
{
    if (mode && mode<7) {
        p[54]=g_FieldHud_EquipSubStateTable[p[52]];
        p[53]=p[52];
        p[52]=mode;
        return 1;
    }
    return 0;
}
