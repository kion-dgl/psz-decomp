// FUN_overlay_12__02120310 - readable. matched: src/ov012/FUN_overlay_12__02120310.c
/* Search the quest list state for a row matching the requested filters. */
#define OV_SELF_02120310
#include "psz_ov012_a.h"

int CityFacA_QuestListFindMatchRow(CityFacA_State_02120310 *s, unsigned int a, unsigned int b, unsigned int c) {
    if (b == 0) {
        if (s->count2 < 32) {
            CityFacA_Entry2_02120310 *e = &s->arr2[s->count2];
            e->a = a;
            e->c = c;
            s->count2++;
            return 1;
        }
    } else {
        if (s->count1 < 32) {
            CityFacA_Entry3_02120310 *e = &s->arr1[s->count1];
            e->a = a;
            e->b = b;
            e->c = c;
            s->count1++;
            return 1;
        }
    }
    return 0;
}
