// FUN_overlay_12__02123c24 - readable. matched: src/ov012/FUN_overlay_12__02123c24.c
/* Return the vertical cursor offset adjustment (-10 or 0) for the active mode. */
#define OV_SELF_02123C24
#include "psz_ov012_a.h"

#ifdef __cplusplus
extern "C" {
#endif
int CityFacA_SoftKbdGetCursorOffsetY(int *s) {
    int v = *s;
    int r = OV_BOOL_TEST((v == 1 || v == 3));
    if (r) return -10;
    return 0;
}
#ifdef __cplusplus
}
#endif
