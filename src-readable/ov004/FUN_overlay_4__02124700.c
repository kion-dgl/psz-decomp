// FUN_overlay_4__02124700 - readable. matched: src/ov004/FUN_overlay_4__02124700.c
/* Draw visible equip candidate item names, badges, and scrollbar. */
#define OV_SELF_02124700
#include "psz_ov004.h"

typedef struct { int item[4]; int idx; int pad[5]; } FieldHud_EquipMenuDrawCandRows_Entry;

void FieldHud_EquipMenuDrawCandRows(char *self) {
    FieldHudDraw unused;
    char head[27];
    char name[27];
    FieldHudPair xy;
    void *base;
    int y;
    int table;
    int i;
    int index;

    if (OV_S32_AT(self, 220) < 0 || OV_S32_AT(self, 220) >= 7) return;
    base = Gp2_MsgMgrGetInstance();
    if (!base) return;
    table = QuestTracker_GetActiveId(G8InteractPrompt_Get());
    vec16_zero(&unused);
    if (OV_S32_AT(self, 204)) {
        TextBoxCanvas_ClearSurface(OV_VPTR_AT(self, 200), 0);
        if (EquipItem_IsEmpty(self + 4 + 28 * OV_S32_AT(self, 220)))
            TextLayer_DrawControlStr(OV_VPTR_AT(self, 200), ResourceTable_LookupEntry(base, table, 2, 0), 15, 0, 2);
        else {
            head[0] = 0;
            if (ItemName_FormatFull(head, self + 4 + 28 * OV_S32_AT(self, 220), 0) == 1)
                TextLayer_DrawControlStr(OV_VPTR_AT(self, 200), head, 15, 0, 2);
        }
    }
    {
        int off = OV_S32_AT(self, 220) * 28;
        void *m = ItemInfoWin_GetInstance();
        ItemStatBox_DrawPrimaryBadge(m, self + 4 + off, OV_S32_AT(self + 24, off), &g_FieldHud_EquipBadgeOrigin);
    }
    xy = *(FieldHudPair *)&g_FieldHud_EquipMenuCoords[8];
    xy.y += 0x15000;
    y = 0;
    for (i = 0; i < 4; i++) {
        index = i + OV_S32_AT(self, 232);
        if (OV_S32_AT(self, 204)) {
            if (index == OV_S32_AT(self, 244) - 1)
                TextLayer_DrawControlStr(OV_VPTR_AT(self, 200), ResourceTable_LookupEntry(base, table, 2, 1), 15, y + 21, 2);
            else {
                name[0] = 0;
                if (ItemName_FormatFull(name, (FieldHud_EquipMenuDrawCandRows_Entry *)g_FieldHud_EquipCandidates + index, 0) == 1)
                    TextLayer_DrawControlStr(OV_VPTR_AT(self, 200), name, 15, y + 21, 2);
            }
        }
        if (index < OV_S32_AT(self, 244) - 1) {
            ItemStatBox_DrawPrimaryBadge(ItemInfoWin_GetInstance(), (FieldHud_EquipMenuDrawCandRows_Entry *)g_FieldHud_EquipCandidates + index, ((FieldHud_EquipMenuDrawCandRows_Entry *)g_FieldHud_EquipCandidates + index)->idx, &xy);
            xy.y += 0xd000;
        }
        y += 13;
    }
    OV_S32_AT(self, 204) = OV_BOOL_TEST(OV_S32_AT(self, 232) != OV_S32_AT(self, 236));
    if (OV_S32_AT(self, 244) > 4)
        FieldHud_EquipMenuDrawScrollbar(self, 1);
}
