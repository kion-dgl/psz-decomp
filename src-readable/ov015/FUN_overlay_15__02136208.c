// FUN_overlay_15__02136208 - readable. matched: src/ov015/FUN_overlay_15__02136208.c
/* Draw a wide string centered inside fixed-width horizontal glyph cells. */
#define OV_SELF_02136208
#include "psz_ov015_b.h"

void WifiPlayB_DrawFixedWidthWideStr(void *dest, int x, int y, int style, int advance, unsigned short *text, int font) {
    while(*text) {
        char *fonts=g_WifiPlayB_TextCanvasMgr;
        void *f=fonts+font*8;
        unsigned glyph=Font_LookupGlyphIndex(f, *text);
        signed char *metrics;
        if(glyph==65535)glyph=(OV_U16PTR(*OV015B_VPPTR(f)))[1];
        metrics=NNS_G2dFontGetCharWidthsFromIndex(f, glyph);
        WifiPlayB_DrawCanvasGlyph(dest, x+((advance-metrics[2])>>1), y, style, *text, font);
        text++;
        x+=advance;
    }
}
