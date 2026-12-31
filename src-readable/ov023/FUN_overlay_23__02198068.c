// FUN_overlay_23__02198068 - readable. matched: src/ov023/FUN_overlay_23__02198068.c
/* Flag the Rappy actor as escaped and snapshot its current HP. */
#define OV_SELF_02198068
#include "psz_ov023.h"

void EnemyTower_RappyMarkEscaped(char *p) { OV_U32_AT(p, 0xd4)=1; OV_S32_AT(p, 0xd8)=OV_S16_AT(p, 0x2c); }
