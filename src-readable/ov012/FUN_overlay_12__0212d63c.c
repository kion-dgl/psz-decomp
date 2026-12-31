// FUN_overlay_12__0212d63c - readable. matched: src/ov012/FUN_overlay_12__0212d63c.c
/* Measure multi-line notice text and draw it centered on the main canvas. */
#define OV_SELF_0212D63C
#include "psz_ov012_b.h"

void CityFacB_CatalogUi_DrawCenteredNotice(char *text, int style) {
    char buf[256];
    int count_cur, width, height, i, maxwidth;
    if (text) {
        count_cur = PSZ_StrNLen(text, 255);
        PSZ_StrCopyPadControl1(buf, text, count_cur);
        buf[count_cur] = 0;
        width = 0;
        height = 10;
        maxwidth = 0;
        for (i = 0; i < 256; i++) {
            if (buf[i] == '\n') {
                if (maxwidth < width) maxwidth = width;
                width = 0;
                height += 10;
            } else if (buf[i] == 0) {
                if (maxwidth < width) maxwidth = width;
                width = maxwidth;
                break;
            } else
                width += 5;
        }
        CityFacB_TextMgr_DrawMainControlStr(text, g_CityFacB_CatalogUiState.x - width / 2, g_CityFacB_CatalogUiState.y - height / 2, style);
    }
}
