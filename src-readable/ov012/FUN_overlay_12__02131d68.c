// FUN_overlay_12__02131d68 - readable. matched: src/ov012/FUN_overlay_12__02131d68.c
/* Merge the 2-bit palette/priority attribute bits into a cell OAM attribute word. */
#define OV_SELF_02131D68
#include "psz_ov012_c.h"

unsigned int CityFacC_SpriteMgr_MergeCellAttr(unsigned short *self, unsigned int value)
{
    return (unsigned short)(((self[3] & 3u) << 10) | (value & ~0xc00u));
}
