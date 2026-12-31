// FUN_overlay_10__0211ed1c - readable. matched: src/ov010/FUN_overlay_10__0211ed1c.c
/* Pre-fill the software keyboard's wide-character text buffer and redraw its text canvas. */
#define OV_SELF_0211ED1C
#include "psz_ov010.h"

typedef struct KbWideInputState {
    unsigned int    mode;
    unsigned char   padHead[0x84];
    unsigned short *wideBuf;
    signed char    *narrowBuf;
    int             maxLen;
    unsigned char   padMid[0x0e];
    short           curLen;
    unsigned char   padTail[0x0c];
    unsigned char   textCanvas[4];
} KbWideInputState;

void WifiMenu_Kb_SetWideText(KbWideInputState *kb, unsigned short *srcText, int maxChars)
{
    int isWide = kb->mode <= 3 && ((1u << kb->mode) & 11);

    if (!isWide)
        return;
    if (!srcText || !kb->wideBuf)
        return;
    if (maxChars >= kb->maxLen)
        maxChars = kb->maxLen;
    kb->curLen = 0;
    while (kb->curLen < maxChars) {
        unsigned short glyph = srcText[kb->curLen];
        if (glyph == 0)
            break;
        kb->wideBuf[kb->curLen] = glyph;
        kb->curLen++;
    }
    TextBoxCanvas_ClearSurface(kb->textCanvas, 0);
    TextLayer_DrawWideStr(kb->textCanvas, kb->wideBuf, 8, 0, 2);
}
