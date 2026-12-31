// FUN_overlay_12__02129acc - readable. matched: src/ov012/FUN_overlay_12__02129acc.c
/* Render the trade lobby prompt, available partner names, and cursor sprite. */
#define OV_SELF_02129ACC
#include "psz_ov012_b.h"

void CityFacB_TradeLobby_Draw(int *self)
{
    signed char copy[256];
    Draw draw;
    const char *text;
    const unsigned char *record;
    int i, width, height, maxwidth, ch, y, handle;
    const unsigned short *wide;
    if (self[16] != 1) return;
    if (self[25]) { CityFacB_TextMgr_ClearMain(); return; }
    if (self[24] && CityFacB_TradeMgr_IsTextReady()) {
        CityFacB_TextMgr_ClearMain();
        self[24] = 0;
        if (self[18] == 0) {
            text = CityFacB_TradeMgr_LookupMsg(20);
            if (text) {
                crt_memcpy(copy, text, 256);
                width = 0; height = 10; maxwidth = 0;
                for (i = 0; i < 256; i++) {
                    ch = copy[i];
                    if (ch == 10) { if (maxwidth < width) maxwidth = width; width = 0; height += 10; }
                    else if (ch == 0) { if (maxwidth < width) maxwidth = width; width = maxwidth; break; }
                    else width += 5;
                }
                CityFacB_TextMgr_DrawMainControlStr(text, 126 - width / 2, 98 - height / 2, 2);
            }
        } else {
            text = CityFacB_TradeMgr_LookupMsg(21);
            width = CityFacB_TradeLobby_MeasureAsciiWidth(text);
            CityFacB_TextMgr_DrawMainControlStr(text, 126 - width / 2, 60, 2);
            y = 86;
            for (i = 0; i < 4; i++) if (self[19 + i] && i != G8NetMode_GetLocalSlot(g_Arm9_NetSessionCtx)) {
                record = CityFacB_TradeNet_GetPartyMemberName(i);
                if (record) {
                    if (OV012B_EBOOL_NZ(*OV012B_CS8PTR(record) == 1)) width = CityFacB_TradeLobby_MeasureAsciiWidth(record + 2);
                    else {
                        int count_cur;
                        wide = OV012B_CU16PTR((OV_UINT(record) + 2u));
                        width = 0;
                        if (wide) for (count_cur = 0; count_cur < 256; count_cur++, wide++) { if (!*wide) break; width += 10; }
                    }
                    CityFacB_TextMgr_DrawMainDispatchStr(record, 126 - width / 2, y, 2);
                    y += 12;
                }
            }
        }
    }
    handle = CityFac_GfxBank_GetHandle(2);
    draw.glyph = 0; draw.a = 0; draw.b = 0; draw.glyph = 0; draw.a = 0; draw.b = 0; draw.y = 0; draw.x = 0;
    if (self[18] > 0) {
        draw.x = 41 << 12;
        draw.y = (OV_UINT(self[17]) * 12u + 85u) << 12;
        draw.glyph = 7;
        SubHudSprite_Submit(&draw, handle);
    }
    draw.x = 40 << 12;
    draw.y = 49 << 12;
    draw.glyph = 14;
    SubHudSprite_Submit(&draw, handle);
}
