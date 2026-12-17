// FUN_overlay_12__02120570 - readable. matched: src/ov012/FUN_overlay_12__02120570.c
/* Return the currently highlighted quest or mission identifier. */
#define OV_SELF_02120570
#include "psz_ov012_a.h"

unsigned int CityFacA_QuestListGetSelectedQuestId(char *self, int selector) { if(selector==3) { unsigned int index=OV012A_DEREF_U32(self+ 3028); return OV012A_DEREF_U32(self+ 56+12*index); } return 0; }
