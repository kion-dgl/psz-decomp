// FUN_overlay_19__02199378 - readable. matched: src/ov019/FUN_overlay_19__02199378.c
/* Copy a 64-byte Dark Falz laser beam descriptor. */
#define OV_SELF_02199378
#include "psz_ov019.h"

void *BossDarkFalz_BeamDescCopy(unsigned int *dst_desc, const unsigned int *src_desc)
{
    dst_desc[0] = src_desc[0];
    OV_PTR_AT(BossDarkFalzVec3, dst_desc, 4) = OV_PTR_AT(const BossDarkFalzVec3, src_desc, 4);
    OV_PTR_AT(BossDarkFalzVec3, dst_desc, 16) = OV_PTR_AT(const BossDarkFalzVec3, src_desc, 16);
    OV_PTR_AT(BossDarkFalzVec3, dst_desc, 28) = OV_PTR_AT(const BossDarkFalzVec3, src_desc, 28);
    dst_desc[10] = src_desc[10];
    dst_desc[11] = src_desc[11];
    dst_desc[12] = src_desc[12];
    dst_desc[13] = src_desc[13];
    dst_desc[14] = src_desc[14];
    dst_desc[15] = src_desc[15];
    return dst_desc;
}
