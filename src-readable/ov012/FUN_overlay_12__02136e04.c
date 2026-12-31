// FUN_overlay_12__02136e04 - readable. matched: src/ov012/FUN_overlay_12__02136e04.c
/* Render page 0 of the extended item panel: ATP/MST/ATA/DFP/EVP, grind, slots, and classes. */
#define OV_SELF_02136E04
#include "psz_ov012_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void CityFacC_ItemStat_DrawPage0Stats(Panel *self)
{
    Draw sprite;
    Header4 header;
    void *cur_digits;
    int cur_offset, cur_value;
    Header4 *pHeader;
    Def *def;
    int cur_mode, cur_icon;
    header = self->header;
    pHeader = &header;
    def = CombatItemDB_GetWeaponGrindRec(pHeader);
    if (!def)
        return;
    vec16_zero(&sprite);
    G10_IconApplyDefaults(&sprite);
    cur_digits = G8TextHud_GetInstance();
    if ((self->fld_168 || self->fld_154) ? 1 : 0)
        CityFacC_ItemStat_DrawBankLabel(self, 8, pHeader->b[1] - 1, 0, 0);
    {
        int item_val = pHeader->b[1];
        if ((item_val >= 14 && item_val <= 16) ? 1 : 0)
            sprite.a = 0x33;
        else
            sprite.a = 0x2f;
    }
    sprite.x = 0xb0000;
    sprite.y = 0x107000;
    SubHudSprite_Submit(&sprite, self->fld_48);
    QuestHud_SpawnToast(cur_digits, 0xd8000, 0x113000, 2, 4, def->stat1, 0);
    G9UiIcon_DrawAt(0x32, 0xb0000, 0x11f000, self->fld_48);
    QuestHud_SpawnToast(cur_digits, 0xd8000, 0x12b000, 2, 4, def->stat2 & 0x7ff, 0);
    cur_mode = 0;
    cur_icon = 0xff;
    cur_value = ItemDB_MapBonusValue(def->kind, def->fld_6);
    cur_offset = 0;
    switch (def->kind) {
    case 2:
        cur_mode = 1;
        cur_icon = 0x30;
        break;
    case 3:
        cur_mode = 1;
        cur_icon = 0x31;
        break;
    case 5:
        cur_mode = 1;
        cur_icon = 0x33;
        break;
    case 6:
        cur_mode = 2;
        cur_offset = 0x19000;
        cur_icon = 0x40;
        break;
    case 7:
        cur_mode = 2;
        cur_offset = 0x14000;
        cur_icon = 0x41;
        break;
    case 8:
        cur_mode = 2;
        cur_offset = 0x28000;
        cur_icon = 0x42;
        break;
    case 9:
        cur_mode = 2;
        cur_offset = 0x1e000;
        cur_icon = 0x43;
        break;
    case 10:
        cur_mode = 2;
        cur_offset = 0x19000;
        cur_icon = 0x44;
        break;
    case 41:
    case 42:
    case 43:
        cur_mode = 3;
        break;
    }
    switch (cur_mode) {
    case 1:
        G9UiIcon_DrawAt(cur_icon, 0xb0000, 0x137000, self->fld_48);
        QuestHud_SpawnToast(cur_digits, 0xd8000, 0x143000, 2, 4, cur_value, 0);
        break;
    case 2:
        G9UiIcon_DrawAt(cur_icon, 0xb0000, 0x137000, self->fld_48);
        G9UiIcon_DrawAt(0x4a, cur_offset + 720896, 0x137000, self->fld_48);
        QuestHud_SpawnToast(cur_digits, 0xd8000, 0x143000, 2, 3, cur_value, 0);
        G9UiIcon_DrawAt(2, 0xf0000, 0x143000, G9UiTexMgr_GetIconCtx(G8PopupFont_GetBank()));
        break;
    case 3:
        G9UiIcon_DrawAt(0x47, 0xb0000, 0x137000, self->fld_48);
        G9UiIcon_DrawAt(0x48, 0xd8000, 0x137000, self->fld_48);
        QuestHud_SpawnToast(cur_digits, 0xd8000, 0x143000, 2, 3, cur_value, 0);
        G9UiIcon_DrawAt(2, 0xf0000, 0x143000, G9UiTexMgr_GetIconCtx(G8PopupFont_GetBank()));
        break;
    }
    sprite.y = 0x14f000;
    sprite.a = 0x45;
    sprite.x = 0xb0000;
    SubHudSprite_Submit(&sprite, self->fld_48);
    sprite.a = 0x21;
    sprite.x = 0xb0000;
    SubHudSprite_Submit(&sprite, self->fld_48);
    QuestHud_SpawnToast(cur_digits, 0xe0000, 0x14f000, 2, 3, def->fld_7, 0);
    CityFacC_ItemStat_DrawClassIcons(self);
    CityFacC_ItemStat_DrawRarityStars(self, (def->stat2 >> 11) + 1);
}

#ifdef __cplusplus
}
#endif
