// FUN_overlay_12__0212d3fc - readable. matched: src/ov012/FUN_overlay_12__0212d3fc.c
/* Set a title unlock bit (0..99) in the bitset if it was previously clear. */
#define OV_SELF_0212D3FC
#include "psz_ov012_b.h"

int CityFacB_TitleFlags_TrySetBit(unsigned int i, unsigned char *bits) {
    if(i<100 && !TitleFlag_IsSet(i,bits)) {
        bits[i>>3]|=OV_U8((1<<(i&7)));
        return 1;
    }
    return 0;
}
