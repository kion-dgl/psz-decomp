// FUN_overlay_12__02137420 - readable. matched: src/ov012/FUN_overlay_12__02137420.c
/* Draw the 14 character-class equip eligibility icons and highlight the player's own class. */
#define OV_SELF_02137420
#include "psz_ov012_c.h"

void CityFacC_ItemStat_DrawClassIcons(int *self)
{
    signed char *player = OV012C_S8PTR(SaveMgr_GetActiveRecord(EquipBag_GetInstance()));
    int cur_cur_class = G9Char_ResolveClassIndex(player[0x20], player[0x22]);
    Draw sprite;
    int i, allowed;
    vec16_zero(&sprite);
    G10_IconApplyDefaults(&sprite);
    sprite.x = 0xad000;
    sprite.y = 0x15a000;
    for (i = 0; i < 7; i++) {
        if (i == cur_cur_class) {
            sprite.a = 0x5c;
            SubHudSprite_Submit(&sprite, self[18]);
        }
        allowed = 0;
        switch ((OV_U8PTR(self))[0x13c]) {
        case 0: {
            Id id = *(const Id *)(OV_CPTR(self)+ 316);
            unsigned int *info = CombatItemDB_GetWeaponGrindRec(&id);
            if (info)
                allowed = ((info[0] >> 20) & (1 << i)) != 0;
            break;
        }
        case 1: {
            Id id = *(const Id *)(OV_CPTR(self)+ 316);
            unsigned short *info = CombatItemDB_GetArmorGrindRec(&id);
            if (info)
                allowed = (((unsigned int)info[7] >> 2) & (1 << i)) != 0;
            break;
        }
        }
        sprite.a = allowed ? g_CityFacC_ClassIconGlyphTable[i] : 0x4c;
        SubHudSprite_Submit(&sprite, self[18]);
        sprite.x += 0xb000;
    }
}
