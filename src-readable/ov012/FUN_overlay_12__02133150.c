// FUN_overlay_12__02133150 - readable. matched: src/ov012/FUN_overlay_12__02133150.c
/* Compute a 32-bit sort key for an item key to order items consistently in shop lists. */
#define OV_SELF_02133150
#include "psz_ov012_c.h"

unsigned int CityFacC_ShopList_CalcSortKey(void *unused_ctx, const Id_12_3150 *in)
{
    Id_12_3150 t1, t2, t3, t4, copy;
    unsigned char a, b, c;
    unsigned int high, full;
    copy = *in;
    t1 = copy; a = (OV012C_VOL_PTR(Id_12_3150, &t1))->b[0];
    t2 = copy; b = t2.b[1];
    t3 = copy; c = t3.b[0];
    if (c == 0) {
        if (b == 17) high = 295;
        else high = b * 10;
    } else
        high = a * 255 + b * 10;
    t4 = copy;
    full = ((unsigned int)t4.b[0] << 24) | ((unsigned int)t4.b[1] << 16) | ((unsigned int)t4.b[2] << 8) | t4.b[3];
    full = (unsigned short)full;
    return (high << 16) | full;
}
