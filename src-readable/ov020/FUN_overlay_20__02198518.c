// FUN_overlay_20__02198518 - readable. matched: src/ov020/FUN_overlay_20__02198518.c
/* Hide Reyburn's breakable horn model part and record the broken-horn status flag. */
#define OV_SELF_02198518
#include "psz_ov020.h"

void BossReyburn_HideHornPart(unsigned int *p) { ModelPartList_SetPartVisible(p,1,0); p[59]|=128; }
