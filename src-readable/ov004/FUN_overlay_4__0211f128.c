// FUN_overlay_4__0211f128 - readable. matched: src/ov004/FUN_overlay_4__0211f128.c
/* Render one party member's leader badge, HP/PP gauges, and status icons. */
#define OV_SELF_0211F128
#include "psz_ov004.h"

typedef struct {
    int field_0;
    int field_1;
    unsigned int pad : 5;
    unsigned int flags : 2;
    unsigned int rest : 25;
    int field_3;
    int field_4;
    int field_5;
} FieldHud_PartyBarRenderSlot_Record_4;

void FieldHud_PartyBarRenderSlot(int *self, FieldHud_PartyBarRenderSlot_Record_4 *record, int value, int slot) {
    if (slot < 0 || slot >= 3) return;
    self[9] = value;
    if (G8NetMode_IsMultiplayer(g_FieldHud_LinkConfig) && record->field_3 == PartyMgr_GetFirstActiveUid(g_FieldHud_LinkConfig)) {
        FieldHudTriple positions = g_FieldHud_PartyBarLeaderPosX;
        G9UiIcon_DrawAt(106, positions.v[slot], 0x100000, G9UiTexMgr_GetGaugeCtx(G8PopupFont_GetBank()));
    }
    if (record->flags)
        FieldHud_PartyBarDrawStatus(self, record, slot);
    else {
        FieldHudTriple mapping;
        int pos;
        FieldHud_PartyBarDrawMeter(self, record, slot);
        mapping = g_FieldHud_PartyBarSlotOffsetX;
        pos = mapping.v[slot];
        FieldHud_BadgeDrawBuffDebuff(Overlay4Singleton_Get(), pos, &record->field_5);
        FieldHud_BadgeDrawAilment(Overlay4Singleton_Get(), pos, record->field_4);
        FieldHud_PartyBarDrawStatus(self, record, slot);
    }
}
