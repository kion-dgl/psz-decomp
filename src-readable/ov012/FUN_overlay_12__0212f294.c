// FUN_overlay_12__0212f294 - readable. matched: src/ov012/FUN_overlay_12__0212f294.c
/* Dispatch Bestiary rendering between the 2D list view and 3D preview HUD. */
#define OV_SELF_0212F294
#include "psz_ov012_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void CityFacB_Bestiary_Draw(int *ctx) {
    int active = OV_BOOL_TEST((g_CityFacB_CatalogUiState == ctx[2]));
    if (active) {
        if (ctx[17]) {
            if (ctx[17] == 1)
                CityFacB_Bestiary_Draw3DMode(ctx);
        } else
            CityFacB_Bestiary_DrawListMode(ctx);
    }
}

#ifdef __cplusplus
}
#endif
