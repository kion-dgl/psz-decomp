// FUN_overlay_18__02121eb0 - readable. matched: src/ov018/FUN_overlay_18__02121eb0.c
/* Return 1 if the soft keyboard input buffer contains at least one non-space character. */
#define OV_SELF_02121EB0
#include "psz_ov018.h"

#ifdef __cplusplus
extern "C" {
#endif

int WirelessMenu_KbHasNonSpaceChar(WirelessMenuKbWideView *kb)
{
    unsigned int kb_mode = kb->mode;
    int space_ch = (kb_mode == 0 || kb_mode == 1 || kb_mode == 3) ? 0x3000 : 0x20;
    if (OV_BOOL_TEST(kb_mode == 0 || kb_mode == 1 || kb_mode == 3)) {
        unsigned short ch;
        for (int idx = 0; idx < kb->max_len && (ch = kb->wbuf[idx]) != 0; idx++) {
            if (space_ch != ch)
                return 1;
        }
    } else {
        signed char ch;
        for (int idx = 0; idx < kb->max_len && (ch = kb->nbuf[idx]) != 0; idx++) {
            if (space_ch != ch)
                return 1;
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
