// FUN_overlay_4__0212452c - readable. matched: src/ov004/FUN_overlay_4__0212452c.c
/* Draw visible equipped slot labels, item names, badges, and scrollbar. */
#define OV_SELF_0212452C
#include "psz_ov004.h"

typedef struct {
    unsigned char b[4];
    int w[3];
} FieldHud_EquipMenuDrawEquippedRows_Item;
typedef struct {
    unsigned char data[0x10];
    int kind;
    int unk14;
    int valid;
} FieldHud_EquipMenuDrawEquippedRows_Entry;
typedef struct {
    int unk0;
    FieldHud_EquipMenuDrawEquippedRows_Entry entries[7];
    void *textBox;
    int dirty;
    int padD0[6];
    int scroll;
    int prevScroll;
    int unkF0;
    int count;
} FieldHud_EquipMenuDrawEquippedRows_Menu;

void FieldHud_EquipMenuDrawEquippedRows(FieldHud_EquipMenuDrawEquippedRows_Menu *self)
{
    void *base;
    int y2;
    int table;

    base = Gp2_MsgMgrGetInstance();
    if (!base)
        return;
    table = QuestTracker_GetActiveId(G8InteractPrompt_Get());
    if (self->dirty) {
        int y;
        int i;
        TextBoxCanvas_ClearSurface(self->textBox, 0);
        y = 0;
        for (i = 0; i < 5; i++) {
            int index = i + self->scroll;
            if (index < self->count) {
                if (self->entries[index].valid == 1) {
                    if (EquipItem_IsEmpty(&self->entries[index]))
                        TextLayer_DrawControlStr(self->textBox, ResourceTable_LookupEntry(base, table, 2, 0), 26, y, 2);
                    else {
                        char text[28];
                        text[0] = 0;
                        if (ItemName_FormatFull(text, &self->entries[index], 0) == 1) {
                            if (FieldHud_EquipMenuIsUnitSlot(self, self->entries[index].kind))
                                TextLayer_DrawControlStr(self->textBox, text, 26, y, 2);
                            else
                                TextLayer_DrawControlStr(self->textBox, text, 15, y, 2);
                        }
                    }
                    y += 13;
                }
            }
        }
    }
    {
        FieldHud_EquipMenuDrawEquippedRows_Item item;
        FieldHudEquipKinds kinds = g_FieldHud_EquipSlotKindIds;
        FieldHudPair pos;
        FieldHudKey4 key;
        FieldHudPair origin;
        int i = 0;

        y2 = 0;
        origin.x = g_FieldHud_EquipMenuCoords[8];
        origin.y = g_FieldHud_EquipMenuCoords[9];
        for (; i < 5; i++) {
            int index = i + self->scroll;
            if (index < self->count) {
                if (self->entries[index].valid == 1) {
                    BattleItemEntry_Copy(&item, &self->entries[index]);
                    key = *(FieldHudKey4 *)&item;
                    if (ItemKey_IsEmpty(&key)) {
                        item.b[0] = kinds.b[self->entries[index].kind];
                        if (self->entries[index].kind == 6)
                            item.b[1] = 17;
                    }
                    pos = origin;
                    if (FieldHud_EquipMenuIsUnitSlot(self, self->entries[index].kind) == 1)
                        pos.x += 0xa000;
                    pos.y += y2 << 12;
                    ItemStatBox_DrawPrimaryBadge(ItemInfoWin_GetInstance(), &item, self->entries[index].unk14, &pos);
                    y2 += 13;
                }
            }
        }
    }
    self->dirty = (self->scroll != self->prevScroll);
    if (self->count > 5)
        FieldHud_EquipMenuDrawScrollbar(self, 0);
}
