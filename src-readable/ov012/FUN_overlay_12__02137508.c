// FUN_overlay_12__02137508 - readable. matched: src/ov012/FUN_overlay_12__02137508.c
/* Draw up to 7 rarity star icons (gold for 1..5, special color for 6..7) on the stat panel. */
#define OV_SELF_02137508
#include "psz_ov012_c.h"

void CityFacC_ItemStat_DrawRarityStars(int *obj, int count)
{
    int temp_buf[4], i;
    vec16_zero(temp_buf);
    G10_IconApplyDefaults(temp_buf);
    temp_buf[2] = 0xb3000;
    temp_buf[3] = 0x167000;
    for (i = 0; i < 7; i++, temp_buf[2] += 0xa000) {
        if (i < count) {
            *OV012C_S16PTR(temp_buf)= (i < 5) ? 40 : 42;
        } else if (i < 5) {
            *OV012C_S16PTR(temp_buf)= 41;
        } else
            continue;
        SubHudSprite_Submit(temp_buf, obj[18]);
    }
}
