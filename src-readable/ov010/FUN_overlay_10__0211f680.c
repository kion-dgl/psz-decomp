// FUN_overlay_10__0211f680 - readable. matched: src/ov010/FUN_overlay_10__0211f680.c
/* Return 1 if the software keyboard buffer contains at least one non-space character. */
#define OV_SELF_0211F680
#include "psz_ov010.h"

struct KbBufferView {
    unsigned int    mode;
    unsigned char   pad[0x84];
    unsigned short *wideBuf;
    signed char    *narrowBuf;
    int             maxLen;
};

#ifdef __cplusplus
extern "C" {
#endif
int WifiMenu_Kb_HasNonSpaceText(KbBufferView *kb)
{
    unsigned int inputMode = kb->mode;
    int spaceChar = (inputMode == 0 || inputMode == 1 || inputMode == 3) ? 0x3000 : 0x20;

    if (OV10_ENUM_TEST(inputMode == 0 || inputMode == 1 || inputMode == 3)) {
        unsigned short glyph;
        for (int idx = 0; idx < kb->maxLen && (glyph = kb->wideBuf[idx]) != 0; idx++) {
            if (spaceChar != glyph)
                return 1;
        }
    } else {
        signed char glyph;
        for (int idx = 0; idx < kb->maxLen && (glyph = kb->narrowBuf[idx]) != 0; idx++) {
            if (spaceChar != glyph)
                return 1;
        }
    }
    return 0;
}
#ifdef __cplusplus
}
#endif
