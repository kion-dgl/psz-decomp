// FUN_overlay_12__0212d2a8 - readable. matched: src/ov012/FUN_overlay_12__0212d2a8.c
/* Look up a valid race/class catalog slot by side, race, and gender. */
#define OV_SELF_0212D2A8
#include "psz_ov012_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void *CityFacB_Catalog_FindClassSlot(Row *ctx, unsigned int side, unsigned int x, unsigned int y) {
    if (side < 2 && x < 3 && y < 3) {
        int index = G9Char_ResolveClassIndex(x, y);
        if (index != 7) {
            Slot *state = &ctx[index].sides[side];
            int is_valid = OV_BOOL_TEST((state->b[4] >= 0));
            if (is_valid) return state;
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
