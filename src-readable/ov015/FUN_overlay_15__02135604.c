// FUN_overlay_15__02135604 - readable. matched: src/ov015/FUN_overlay_15__02135604.c
/* Return 1 if both strings are at least count bytes and share that suffix. */
#define OV_SELF_02135604
#include "psz_ov015_b.h"

int WifiPlayB_HasFileSuffix(char *a, char *b, int count) {
    int na=G10_StrLen(a), nb=G10_StrLen(b);
    if(na<count||nb<count)return 0;
    if(!CRT_MemCmp(a+(na-count), b+(nb-count), count))return 1;
    return 0;
}
