// FUN_overlay_12__02123b7c - readable. matched: src/ov012/FUN_overlay_12__02123b7c.c
/* Return nonzero when a keycode is not 0xFFFF and falls within valid key ranges. */
#define OV_SELF_02123B7C
#include "psz_ov012_a.h"

#ifdef __cplusplus
extern "C" {
#endif
int CityFacA_SoftKbdIsValidKey(void *unused, unsigned int value) {
    if (value != 0xffff)
        return ((value <= 49) ? 1 : 0) || ((value >= 50 && value <= 56) ? 1 : 0);
    return 0;
}
#ifdef __cplusplus
}
#endif
