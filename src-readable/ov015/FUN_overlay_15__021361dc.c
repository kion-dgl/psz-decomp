// FUN_overlay_15__021361dc - readable. matched: src/ov015/FUN_overlay_15__021361dc.c
/* Draw a single glyph onto a character canvas using the indexed font. */
#define OV_SELF_021361DC
#include "psz_ov015_b.h"

int WifiPlayB_DrawCanvasGlyph(void *surface, int x, int y, unsigned int color, unsigned short glyph, int index) {
    return NNS_G2dCharCanvasDrawChar(surface, OV_CPTR(g_WifiPlayB_TextCanvasMgr)+index*8, x, y, color, glyph);
}
