// FUN_overlay_22__0219cc58 - readable. matched: src/ov022/FUN_overlay_22__0219cc58.c
/* Return 1 if Chaos is in combine-ready state 7 (>=45 frames) or state 8. */
#define OV_SELF_0219CC58
#include "psz_ov022.h"

int BossMech_ChaosIsCombining(int *p) {
    int result = 0;
    switch (p[17]) {
    case 7:
        if (p[18] >= 45)
            result = 1;
        break;
    case 8:
        result = 1;
        break;
    }
    return result;
}
