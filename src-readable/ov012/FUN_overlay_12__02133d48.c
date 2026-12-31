// FUN_overlay_12__02133d48 - readable. matched: src/ov012/FUN_overlay_12__02133d48.c
/* Render the item name, tech level, rarity/category labels, and equip status in the info window. */
#define OV_SELF_02133D48
#include "psz_ov012_c.h"

void CityFacC_ShopInfoWin_DrawDetailText(int *self)
{
    unsigned char *item = OV_U8PTR((self + 79));
    int learned, state, i;
    unsigned cur_copy[4];
    char cur_name[28], text[32];
    Draw draw;
    if (!self[93]) return;
    if (CombatItem_HasCategory(item, 3) && CombatItem_HasSubCategory(item, 1)) {
        unsigned char *tbl = SaveMgr_GetActiveRecord(EquipBag_GetInstance()) + 44;
        learned = *(tbl + item[2] + 43);
        if (CityFacC_ShopItem_IsTechLearned(item, ((int)(self[80] & 0x3fc000)) >> 14)) state = 0;
        else if (!CityFacC_ShopInfoWin_CanEquipItem(self + 79)) state = 2;
        else if (learned > 0) state = 0;
        else state = 1;
        if (self[83] != state || (self[85] && state == 0)) {
            TextBoxCanvas_ClearSurface(self + 34, 0);
            self[83] = state;
            switch (state) {
            case 1:
            case 2:
                TextLayer_DrawControlStr(self + 34, ((const char *(*)(int))self[93])(state), 0, 0, 2);
                break;
            case 0:
                BattleItemEntry_Clear(cur_copy);
                (OV_U8PTR(cur_copy))[0] = item[0];
                (OV_U8PTR(cur_copy))[1] = item[1];
                (OV_U8PTR(cur_copy))[2] = item[2];
                (OV_U8PTR(cur_copy))[3] = item[3];
                cur_copy[1] = (cur_copy[1] & 0xffc03fffu) | ((unsigned)learned << 14);
                if (!ItemName_FormatFull(cur_name, cur_copy, 1)) cur_name[0] = 0;
                TextFmt_Printf(text, 32, ((const char *(*)(int))self[93])(0), cur_name);
                TextLayer_DrawControlStr(self + 34, text, 0, 0, 2);
                break;
            }
        }
        vec16_zero(&draw);
        G10_IconApplyDefaults(&draw);
        draw.x = 128 << 12;
        draw.y = 288 << 12;
        draw.glyph = 2;
        SubHudSprite_Submit(&draw, self[17]);
    } else if (self[83] != -1) {
        TextBoxCanvas_ClearSurface(self + 34, 0);
        self[83] = -1;
    }
}
