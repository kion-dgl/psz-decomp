// FUN_overlay_15__02131518 - readable. matched: src/ov015/FUN_overlay_15__02131518.c
/* Move the scrollbar thumb sprite to the clamped Y offset and save it. */
#define OV_SELF_02131518
#include "psz_ov015_b.h"

void WifiPlayB_MoveScrollThumb(unsigned int value) {
    char *p = g_WifiPlayB_ScrollBar;
    WifiPlayB_SetSpritePos(*OV015B_VPPTR(p), -1, *OV_U16PTR((p + 16)), value + *OV_U16PTR((p + 18)));
    g_WifiPlayB_ScrollBar[26] = OV_U8(value);
}
