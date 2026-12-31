// FUN_overlay_12__0212ca94 - readable. matched: src/ov012/FUN_overlay_12__0212ca94.c
/* Zero all newly-unlocked enemy, quest, and title progress buffers. */
#define OV_SELF_0212CA94
#include "psz_ov012_b.h"

char *CityFacB_CatalogProgress_Reset(char *ctx) {
    FbMem_ZeroBytes(ctx,69);
    FbMem_ZeroBytes(ctx+69,12);
    FbMem_ZeroBytes(ctx+81,100);
    FbMem_ZeroBytes(ctx+184,12);
    *OV_S32PTR((ctx+184))=0;
    *OV_S32PTR((ctx+188))=0;
    *OV_S32PTR((ctx+192))=0;
    return ctx;
}
