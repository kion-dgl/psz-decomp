// FUN_overlay_12__021204e4 - readable. matched: src/ov012/FUN_overlay_12__021204e4.c
/* Test whether a story or quest completion flag bit is set. */
#define OV_SELF_021204E4
#include "psz_ov012_a.h"

#ifdef __cplusplus
extern "C" {
#endif
int CityFacA_StoryBitIsSet(CityFacA_S_021204E4 *p, int bit) {
    int valid;
    if (bit < 0) valid = 0;
    else if (bit >= 256) valid = 0;
    else valid = 1;
    int out_result;
    if (valid)
        out_result = (p->bits[bit / 32] & (1U << (bit % 32))) != 0;
    else
        out_result = 0;
    return out_result;
}
#ifdef __cplusplus
}
#endif
