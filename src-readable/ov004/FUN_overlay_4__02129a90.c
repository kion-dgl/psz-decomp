// FUN_overlay_4__02129a90 - readable. matched: src/ov004/FUN_overlay_4__02129a90.c
/* Alternate between two active buff/debuff indicators every 30 frames. */
#define OV_SELF_02129A90
#include "psz_ov004.h"

typedef struct {
    int cnt[12];
    int flag[12];
} FieldHud_BadgeStepAlternate_S;

int FieldHud_BadgeStepAlternate(FieldHud_BadgeStepAlternate_S *p, int index, const int *pair) {
    if (pair[0] && pair[1]) {
        p->cnt[index]++;
        if (p->cnt[index] > 30) {
            p->cnt[index] = 0;
            return p->flag[index] == 0;
        }
        return p->flag[index];
    }
    if (pair[0]) return 0;
    if (pair[1]) return 1;
    return -1;
}
