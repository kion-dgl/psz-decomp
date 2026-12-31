// FUN_overlay_12__02125f28 - readable. matched: src/ov012/FUN_overlay_12__02125f28.c
/* Append a selectable option entry to the dialog box if capacity allows. */
#define OV_SELF_02125F28
#include "psz_ov012_a.h"

int CityFacA_DialogBoxAddOption(struct CityFacA_List_02125F28 *p, unsigned int value) {
    int index = p->count;
    if (index < 4) {
        p->items[index] = value;
        p->count++;
        p->state = 0;
        p->flags |= 1;
        return index;
    }
    return -1;
}
