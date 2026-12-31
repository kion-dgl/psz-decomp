// FUN_overlay_12__0212b71c - readable. matched: src/ov012/FUN_overlay_12__0212b71c.c
/* Render the trade background, partner names, cursor, 16 offer icons, and Meseta. */
#define OV_SELF_0212B71C
#include "psz_ov012_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void CityFacB_TradeMgr_Draw(int *self) {
    /* note: declaration order preserved for stack layout */
    Draw background;
    Draw draw;
    Item selected;
    Point first;
    Point second;
    int busy, handle, row, col, total, quantity;
    SlotItem *item;
    void *renderer;
    if (!self[16]) return;
    vec16_zero(&background);
    G10_IconApplyDefaults(&background);
    background.x = 0;
    background.y = 5 << 12;
    background.glyph = 0;
    SubHudSprite_Submit(&background, CityFac_GfxBank_GetHandle(3));
    if (OV012B_BOOL_NZ(g_CityFacB_TradeLobbyPtr) || CityFac_ItemList_IsOpen()) return;
    busy = CityFacB_ConfirmDlg_IsOpen(self[22], self);
    if (self[27]) {
        CityFacB_TextMgr_DrawMainDispatchStr(CityFacB_TradeNet_GetPartyMemberName(G8NetMode_GetLocalSlot(g_Arm9_NetSessionCtx)), g_CityFacB_TradeNameDrawCoords[0], g_CityFacB_TradeNameDrawCoords[1], 2);
        CityFacB_TextMgr_DrawMainDispatchStr(CityFacB_TradeNet_GetPartyMemberName(self[111]), g_CityFacB_TradeNameDrawCoords[0], g_CityFacB_TradeNameDrawCoords[2], 2);
    }
    vec16_zero(&draw);
    G10_IconApplyDefaults(&draw);
    BattleItemEntry_Clear(&selected);
    if (!busy) {
        handle = CityFac_GfxBank_GetHandle(2);
        if (self[110] == 0) {
            draw.x = g_CityFacB_TradeGridColX[self[108]] << 12;
            draw.y = g_CityFacB_TradeGridRowY[self[109]] << 12;
            draw.glyph = 0;
            SubHudSprite_Submit(&draw, handle);
        } else if (self[110] == 1) {
            draw.x = 85 << 12;
            draw.y = 59 << 12;
            draw.glyph = 19;
            SubHudSprite_Submit(&draw, handle);
        } else if (self[110] == 2) {
            draw.x = 85 << 12;
            draw.y = 80 << 12;
            draw.glyph = 20;
            SubHudSprite_Submit(&draw, handle);
        }
        if (OV012B_BOOL_NZ(self[114])) {
            draw.x = 85 << 12;
            draw.y = 120 << 12;
            draw.glyph = 13;
            SubHudSprite_Submit(&draw, handle);
        }
    }
    total = 0;
    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++, total++) {
            if (row <= 1)
                item = OV_PTR(SlotItem *, (OV_CPTR(self) + 112)) + total;
            else
                item = OV_PTR(SlotItem *, (OV_CPTR(self) + 272)) + (total - 8);
            if (OV012B_BOOL_NZ(EquipItem_IsEmpty(item) == 0) && G8Item_GetMesetaValue(item)) {
                draw.x = g_CityFacB_TradeIconColX[col] << 12;
                draw.y = g_CityFacB_TradeIconRowY[row] << 12;
                draw.glyph = CityFac_ItemIcon_GetGlyph(item);
                SubHudSprite_Submit(&draw, CityFac_GfxBank_GetHandle(0));
                if (self[108] == col && self[109] == row && self[110] == 0) {
                    selected.h = item->item.h;
                    selected.t = item->item.t;
                }
            }
        }
    }
    handle = CityFac_GfxBank_GetHandle(0);
    {
        int ax = g_CityFacB_TradeMesetaCoords[1];
        int ay = g_CityFacB_TradeMesetaCoords[2];
        first.x = ax;
        first.y = ay;
        second.x = g_CityFacB_TradeMesetaCoords[3];
        second.y = g_CityFacB_TradeMesetaCoords[4];
    }
    renderer = G8TextHud_GetInstance();
    quantity = G8Item_GetMesetaValue(self + 63);
    HudNumber_DrawCounter(renderer, &first, 0, 8, quantity, handle, -1, 8, 0);
    renderer = G8TextHud_GetInstance();
    quantity = G8Item_GetMesetaValue(self + 103);
    HudNumber_DrawCounter(renderer, &second, 0, 8, quantity, handle, -1, 8, 0);
    CityFac_ItemCard_SetItem(&selected);
    CityFac_ItemCard_DrawSummary(&selected, self[27]);
    self[27] = 0;
}

#ifdef __cplusplus
}
#endif
