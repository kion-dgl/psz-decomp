// FUN_overlay_23__02199e40 - readable. matched: src/ov023/FUN_overlay_23__02199e40.c
/* Initialize the 4-byte Mother network packet header. */
#define OV_SELF_02199E40
#include "psz_ov023.h"

void EnemyTower_MotherInitPktHeader(char *p)
{
    OV_S8_AT(p, 0x0) = 1;
    OV_S8_AT(p, 0x1) = 0;
    OV_S8_AT(p, 0x2) = 0;
    OV_S8_AT(p, 0x3) = 0;
}
