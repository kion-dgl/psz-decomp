// FUN_overlay_4__02126694 - readable. matched: src/ov004/FUN_overlay_4__02126694.c
/* Return whether the inventory state displays the category header icon (not states 6..9). */
#define OV_SELF_02126694
#include "psz_ov004.h"

int FieldHud_ItemMenuShowCategoryIcon(const unsigned int *p) {switch(p[0]){case 6:case 7:case 8:case 9:return 0;default:return 1;}}
