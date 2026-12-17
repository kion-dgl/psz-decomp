// FUN_overlay_23__0219c168 - readable. matched: src/ov023/FUN_overlay_23__0219c168.c
/* Zero-initialize a Mother movement/warp command payload. */
#define OV_SELF_0219C168
#include "psz_ov023.h"

void EnemyTower_MotherResetMoveCmd(char *p)
{
    OV_S32_AT(p, 0x0) = 0;
    OV_S32_AT(p, 0x4) = 0;
    OV_S32_AT(p, 0x8) = 0;
    OV_S32_AT(p, 0xc) = 0;
    OV_S32_AT(p, 0x10) = 0;
    OV_S8_AT(p, 0x14) = 0;
    OV_S8_AT(p, 0x15) = 0;
    OV_S8_AT(p, 0x16) = 0;
    OV_S8_AT(p, 0x17) = 0;
}
