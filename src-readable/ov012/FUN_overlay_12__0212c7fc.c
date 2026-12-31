// FUN_overlay_12__0212c7fc - readable. matched: src/ov012/FUN_overlay_12__0212c7fc.c
/* Construct a single BG layer slot with screen/char base parameters. */
#define OV_SELF_0212C7FC
#include "psz_ov012_b.h"

void *CityFacB_BgLayer_Ctor(unsigned int *ctx, unsigned int arg_a, unsigned int arg_b, unsigned int arg_c, unsigned int desc) {
    G2dBgLayer_Ctor(ctx);
    ctx[1]=arg_a;
    ctx[2]=arg_b;
    ctx[3]=arg_c;
    ctx[4]=desc;
    if(ctx[0])BgLayer_ZeroHeader(OV_VPTR(ctx[0]));
    return ctx;
}
