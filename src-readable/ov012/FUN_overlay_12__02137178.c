// FUN_overlay_12__02137178 - readable. matched: src/ov012/FUN_overlay_12__02137178.c
/* Render page 2 of the extended item panel: element level, Photon Art, and special effect. */
#define OV_SELF_02137178
#include "psz_ov012_c.h"

void CityFacC_ItemStat_DrawPage2Extra(char *self)
{
    unsigned cur_descriptor[4];
    char cur_attribute[23], cur_name[21];
    Header4 header;
    int kind, kind2;
    u8 *cur_technique;
    Def_ov12 *definition;
    void *empty, *digits;
    int cur_refresh;
    header = *(Header4 *)(self + 316);
    definition = CombatItemDB_GetWeaponGrindRec(header.b);
    if (!definition) return;
    empty = CityFacC_PassMsg_LookupEntry(2, 3);
    digits = G8TextHud_GetInstance();
    if (*OV012C_S32PTR((self + 360)) || *OV012C_S32PTR((self + 340)))
        cur_refresh = 1;
    else
        cur_refresh = 0;
    vec16_zero(cur_descriptor);
    G10_IconApplyDefaults(cur_descriptor);
    kind = definition->fld_5 & 31;
    if (kind == 21) kind = 0;
    G9UiIcon_DrawAt(58, 0xb0000, 0xfb000, *OV012C_VPPTR((self + 72)));
    if (kind) {
        if (cur_refresh && ItemText_ReadPrimaryEntry(cur_attribute, kind)) TextLayer_DrawControlStr(self + 196, cur_attribute, 0, 12, 2);
        G9UiIcon_DrawAt(33, 0xe0000, 0x107000, *OV012C_VPPTR((self + 72)));
        QuestHud_SpawnToast(digits, 0xf0000, 0x107000, 2, 1, definition->fld_5 >> 5, 0);
    } else if (cur_refresh)
        TextLayer_DrawControlStr(self + 256, empty, 72, 12, 2);
    kind2 = definition->f8_kind;
    if (kind2 == 4) kind2 = 0;
    cur_technique = G9PaTable_GetEntry(header.b[1], kind2);
    G9UiIcon_DrawAt(61, 0xb0000, 0x113000, *OV012C_VPPTR((self + 72)));
    if (kind2) {
        if (cur_refresh && ItemText_ReadCategoryEntry(cur_name, header.b[1], kind2)) TextLayer_DrawControlStr(self + 196, cur_name, 2, 36, 2);
        G9UiIcon_DrawAt(71, 0xb0000, 0x12b000, *OV012C_VPPTR((self + 72)));
        QuestHud_SpawnToast(digits, 0xe0000, 0x137000, 2, 3, cur_technique[2], 0);
        G9UiIcon_DrawAt(47, 0xb0000, 0x143000, *OV012C_VPPTR((self + 72)));
        QuestHud_SpawnToast(digits, 0xd8000, 0x14f000, 2, 3, cur_technique[0], 0);
        G9UiIcon_DrawAt(2, 0xf0000, 0x14f000, G9UiTexMgr_GetIconCtx(G8PopupFont_GetBank()));
        G9UiIcon_DrawAt(50, 0xb0000, 0x15b000, *OV012C_VPPTR((self + 72)));
        QuestHud_SpawnToast(digits, 0xd8000, 0x167000, 2, 3, cur_technique[1], 0);
        G9UiIcon_DrawAt(2, 0xf0000, 0x167000, G9UiTexMgr_GetIconCtx(G8PopupFont_GetBank()));
    } else if (cur_refresh)
        TextLayer_DrawControlStr(self + 256, empty, 72, 36, 2);
}
