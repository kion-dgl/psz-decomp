// FUN_overlay_12__0212055c - readable. matched: src/ov012/FUN_overlay_12__0212055c.c
/* Copy the selected category ID from the row table into the active slot. */
#define OV_SELF_0212055C
#include "psz_ov012_a.h"

void *CityFacA_QuestListSelectCategory(char *self, unsigned int index) { OV012A_DEREF_U32(self+20)=OV012A_DEREF_U32(self+ 988+288*index); return self; }
