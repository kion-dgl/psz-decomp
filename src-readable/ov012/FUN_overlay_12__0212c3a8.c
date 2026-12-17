// FUN_overlay_12__0212c3a8 - readable. matched: src/ov012/FUN_overlay_12__0212c3a8.c
/* Draw the confirmation dialog message text, Yes/No choices, and frame sprites. */
#define OV_SELF_0212C3A8
#include "psz_ov012_b.h"

void CityFacB_ConfirmDlg_Draw(int *self)
{
    int handle;
    Draw draw;
    const Row *table = g_CityFacB_ConfirmDlgStyleTable;
    if (!self[17]) {
        int x, y, width, height, i, maxwidth, ch;
        const char *first, *second;
        self[17] = 1;
        CityFacB_TextMgr_FillMainRect(40, 53, 177, 89);
        x = 44; y = 63;
        if (table[self[20]].a) {
            width = 0; height = 10; maxwidth = 0;
            for (i = 0; i < 256; i++) {
                ch = (OV_S8PTR(self))[96 + i];
                if (ch == 10) { if (maxwidth < width) maxwidth = width; width = 0; height += 10; }
                else if (ch == 0) { if (maxwidth < width) maxwidth = width; width = maxwidth; break; }
                else width += 5;
            }
            x = 126 - width / 2; y = 98 - height / 2;
            if (table[self[20]].e) y -= 5;
            else if (table[self[20]].f) y -= 10;
        }
        if (self[18]) CityFacB_TextMgr_DrawMainDispatchStr(OV_CPTR(self) + 352, x, y, 2);
        CityFacB_TextMgr_DrawMainControlStr(OV_CPTR(self) + 96, x, y, 2);
        if (table[self[20]].e) {
            first = CityFac_MsgTable_Lookup(2, 2);
            width = CityFacB_TradeLobby_MeasureAsciiWidth(first);
            CityFacB_TextMgr_DrawMainControlStr(first, 126 - width / 2, 122, 2);
        } else if (table[self[20]].f) {
            first = CityFac_MsgTable_Lookup(2, 0);
            second = CityFac_MsgTable_Lookup(2, 1);
            width = CityFacB_TradeLobby_MeasureAsciiWidth(first);
            CityFacB_TextMgr_DrawMainControlStr(first, 126 - width / 2, 110, 2);
            width = CityFacB_TradeLobby_MeasureAsciiWidth(second);
            CityFacB_TextMgr_DrawMainControlStr(second, 126 - width / 2, 122, 2);
        }
    }
    handle = CityFac_GfxBank_GetHandle(2);
    draw.glyph = 0; draw.a = 0; draw.b = 0; draw.glyph = 0; draw.a = 0; draw.b = 0; draw.y = 0; draw.x = 0;
    draw.x = 41 << 12; draw.glyph = 7;
    if (table[self[20]].e) {
        draw.y = 121 << 12;
        SubHudSprite_Submit(&draw, handle);
    } else if (table[self[20]].f) {
        draw.y = (OV_UINT(self[16]) * 12u + 109u) << 12;
        SubHudSprite_Submit(&draw, handle);
    }
    draw.x = 40 << 12; draw.y = 49 << 12; draw.glyph = 14;
    SubHudSprite_Submit(&draw, handle);
}
