// FUN_overlay_4__0212b480 - readable. matched: src/ov004/FUN_overlay_4__0212b480.c
/* Refresh a targeted pickup item's name, category icon, rarity stars, and count. */
#define OV_SELF_0212B480
#include "psz_ov004.h"

#pragma always_inline on
typedef struct { unsigned char b[4]; } ID;
static inline int is_empty(const ID *k)
{
    unsigned int p = ((unsigned int)k->b[0] << 24) | ((unsigned int)k->b[1] << 16) | ((unsigned int)k->b[2] << 8) | k->b[3];
    return !(p != 0xffffffffU);
}

void FieldHud_TargetHudDrawItemInfo(char *self, unsigned char *entry)
{
    char name[27], label[20], digits[9];
    ID icon;
    FieldHudPair xy;
    ID key, old;
    int i, same, count;

    key = *(ID *)entry;
    if (is_empty(&key) != 1) {
        old = *(ID *)(self + 76);
        same = (old.b[0] == entry[0] && old.b[1] == entry[1] && old.b[2] == entry[2] && old.b[3] == entry[3]);
        for (i = 0; i < 3; i++)
            same &= (OV_PTR(int *, self + 80))[i] == (OV_PTR(int *, entry + 4))[i];
        if (!same)
            FieldHud_TargetHudClearText(self);
        if (entry[0] == 4 && OV_U8_AT(self, 76) == 4) {
            count = G8Item_GetMesetaValue(entry);
            if (count != G8Item_GetMesetaValue(self + 76)) {
                FieldHud_TargetHudClearText(self);
                OV_S32_AT(self, 68) = 30;
            }
        }
        if (OV_S32_AT(self, 4) == 0) {
            if (entry[0] == 4) {
                void *base = Gp2_MsgMgrGetInstance();
                if (base) {
                    const char *fmt = ResourceTable_LookupEntry(base, QuestTracker_GetActiveId(G8InteractPrompt_Get()), 0, 34);
                    if (fmt) {
                        label[0] = 0;
                        digits[0] = 0;
                        FieldHud_TargetHudFormatDigits(self, digits, 9, G8Item_GetMesetaValue(entry));
                        TextFmt_Printf(label, 20, fmt, digits);
                        TextLayer_DrawControlStr(OV_VPTR_AT(self, 0), label, 11, 6, 2);
                        OV_S32_AT(self, 4) = 1;
                    }
                }
            } else if (ItemName_FormatFull(name, entry, 0) == 1) {
                TextLayer_DrawControlStr(OV_VPTR_AT(self, 0), name, 11, 0, 2);
                OV_S32_AT(self, 4) = 1;
            }
        }
        icon = *(ID *)entry;
        if (entry[0] == 4) {
            if (G8Item_GetMesetaValue(entry))
                ItemPreview_DrawCategoryIcon(&icon);
        } else {
            xy = *(const FieldHudPair *)(g_FieldHud_TargetItemCoords + 7);
            ItemPreview_DrawCategoryIcon(&icon);
            count = FieldHud_TargetHudGetItemRarity(self, entry);
            if (count)
                HudNumber_DrawCounter(G8TextHud_GetInstance(), &xy, 2, 1, count, -1, -1, 8, 0);
        }
    } else
        FieldHud_TargetHudClearText(self);
}
