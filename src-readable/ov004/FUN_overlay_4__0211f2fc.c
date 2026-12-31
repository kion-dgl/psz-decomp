// FUN_overlay_4__0211f2fc - readable. matched: src/ov004/FUN_overlay_4__0211f2fc.c
/* Render active status and ailment overlay icons for one party member slot. */
#define OV_SELF_0211F2FC
#include "psz_ov004.h"

typedef struct {
    int field_0;
    int field_4;
    unsigned int pad : 5;
    unsigned int mode : 2;
    unsigned int rest : 25;
    int f0c;
} FieldHud_PartyBarDrawStatus_Entry;

void FieldHud_PartyBarDrawStatus(int *self, FieldHud_PartyBarDrawStatus_Entry *entry, int row) {
    FieldHudPos3 a = g_FieldHud_PartyBarStatusPosA, b = g_FieldHud_PartyBarStatusPosB;
    FieldHudDraw d;
    unsigned short icons[3];
    int handles[3];
    char *other;
    vec16_zero(&d);
    if (entry->mode == 0) {
        other = FieldHud_PartyBarGetInstance();
        if (other) {
            if (QuestTracker_IsObjectiveDone(G8InteractPrompt_Get(), entry->f0c) && OV_S32_AT(other, 148))
                d.h[0] = 31;
            else
                d.h[0] = entry->f0c;
        } else
            d.h[0] = entry->f0c;
        G8Minimap_CopyBasePos(d.xy, b.xy[row]);
        SubHudSprite_Submit(&d, G9UiTexMgr_GetGaugeCtx(G8PopupFont_GetBank()));
    }
    icons[0] = g_FieldHud_PartyBarStatusGlyphs[6];
    icons[1] = g_FieldHud_PartyBarStatusGlyphs[7];
    icons[2] = g_FieldHud_PartyBarStatusGlyphs[8];
    handles[0] = self[9];
    handles[1] = G9UiTexMgr_GetIconCtx(G8PopupFont_GetBank());
    handles[2] = G9UiTexMgr_GetIconCtx(G8PopupFont_GetBank());
    G8Minimap_CopyBasePos(d.xy, a.xy[row]);
    if (entry->mode) {
        d.h[0] = 33;
        SubHudSprite_Submit(&d, self[9]);
    } else {
        d.h[0] = icons[self[8]];
        SubHudSprite_Submit(&d, handles[self[8]]);
    }
}
