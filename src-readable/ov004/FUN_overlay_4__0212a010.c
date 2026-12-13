// FUN_overlay_4__0212a010 - readable. matched: src/ov004/FUN_overlay_4__0212a010.c
/* Compute screen position and facing arrow for one party member on the minimap. */
#define OV_SELF_0212A010
#include "psz_ov004.h"

typedef struct {
    unsigned short icon;
    unsigned short angle;
    int field_04;
    int x;
    int y;
    int active;
} FieldHud_MinimapUpdatePartyDot_Slot;
typedef struct {
    int field_00;
    char pad04[20];
    FieldHud_MinimapUpdatePartyDot_Slot slots[37];
    int f2fc;
    char pad300[12];
    int f30c;
    int baseX;
    int baseY;
    int pad318;
    int f31c;
} FieldHud_MinimapUpdatePartyDot_Obj;

void FieldHud_MinimapUpdatePartyDot(FieldHud_MinimapUpdatePartyDot_Obj *self, int x, int y, unsigned short heading, int slot) {
    int event[5];
    FieldHudU16x4 diagonal, straight;
    int kind;
    int dx, dy;
    int baseX, baseY;
    unsigned short orientation;
    unsigned short angle;

    G8Session_InitDesc(event, g_FieldHud_StageDescRef);
    if (PartyMgr_GetMemberState(slot) == 3 && !AreaKey_IsField(event)) {
        G10_IconApplyDefaults(&self->slots[slot]);
        self->slots[slot].active = 0;
        return;
    }

    diagonal = g_FieldHud_MinimapStraightGlyphs;
    straight = g_FieldHud_MinimapDiagGlyphs;
    orientation = AreaManager_GetBlockMarker(g_FieldHud_StageDescRef);
    if (!self->slots[slot].active) {
        self->slots[slot].active = 1;
        self->field_00 = G8NetMode_GetLocalSlot(g_FieldHud_LinkConfigRef);
        kind = -1;
        if (AreaKey_GetCityVariant(event, &kind) == 1)
            self->f31c = g_FieldHud_MinimapDirOffsetY[kind] + 581632 - g_FieldHud_MinimapDirOffsetX[kind];
        else if (self->f30c == 1) {
            G10_IconApplyDefaults(&self->f2fc);
            self->f30c = 0;
        }
    }

    baseX = self->baseX << 12;
    baseY = self->baseY << 12;
    angle = (unsigned short)((unsigned short)(-(unsigned short)(heading - 0x8000)) + orientation);
    dx = 0;
    dy = 0;
    switch (orientation) {
    case 0:
        dx = x;
        dy = y;
        break;
    case 0x4000:
        dx = y;
        dy = -x;
        angle = (unsigned short)(angle + 32768);
        break;
    case 0x8000:
        dx = -x;
        dy = -y;
        break;
    case 0xc000:
        dx = -y;
        dy = x;
        angle = (unsigned short)(angle + 32768);
        break;
    }

    orientation = (unsigned short)(((unsigned short)(angle + 4096) / 0x2000) * 0x2000);
    if (orientation == 0x2000 || orientation == 0x6000 || orientation == 0xa000 || orientation == 0xe000) {
        self->slots[slot].icon = diagonal.h[slot];
        switch (orientation) {
        case 0x2000: orientation = 0; break;
        case 0x6000: orientation = 0x4000; break;
        case 0xa000: orientation = 0x8000; break;
        case 0xe000: orientation = 0xc000; break;
        }
    } else
        self->slots[slot].icon = straight.h[slot];

    if (AreaKey_GetCityVariant(event, 0) != 1) {
        self->slots[slot].x = baseX + (int)(((long long)dx * 4681 + 2048) >> 12);
        self->slots[slot].y = baseY + (int)(((long long)dy * 4681 + 2048) >> 12);
    } else {
        self->slots[slot].x = dx + baseX;
        self->slots[slot].y = dy + baseY - self->f31c;
        FieldHud_MinimapUpdateBossPortal(self, event);
    }

    if (orientation == 0)
        orientation++;
    self->slots[slot].angle = orientation;
}
