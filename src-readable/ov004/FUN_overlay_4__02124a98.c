// FUN_overlay_4__02124a98 - readable. matched: src/ov004/FUN_overlay_4__02124a98.c
/* Map an equip slot entry's slot kind to its four-way equip category or -1. */
#define OV_SELF_02124A98
#include "psz_ov004.h"

typedef struct
{
    int field[7];
}
FieldHud_EquipMenuGetSlotCategory_Record_02124a98;
int FieldHud_EquipMenuGetSlotCategory(int *p, int index)
{
    switch (((FieldHud_EquipMenuGetSlotCategory_Record_02124a98 *)p)[index].field[5]) {
    case 2:
        return 0;
    case 3:
        return 1;
    case 4:
        return 2;
    case 5:
        return 3;
    default:
        return -1;
    }
}
