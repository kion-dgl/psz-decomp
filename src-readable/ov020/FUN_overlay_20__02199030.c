// FUN_overlay_20__02199030 - readable. matched: src/ov020/FUN_overlay_20__02199030.c
/* Set or clear the airborne movement flag on the BossReyburn actor. */
#define OV_SELF_02199030
#include "psz_ov020.h"

void BossReyburn_SetAirborneFlag(unsigned int *p,int enabled) {if(enabled)p[59]|=4;else p[59]&=~4U;}
