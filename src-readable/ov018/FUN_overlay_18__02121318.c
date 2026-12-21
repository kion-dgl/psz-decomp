// FUN_overlay_18__02121318 - readable. matched: src/ov018/FUN_overlay_18__02121318.c
/* Clear pending keyboard input state and optionally wipe the text buffer and canvas. */
#define OV_SELF_02121318
#include "psz_ov018.h"

void WirelessMenu_KbResetInput(int *kb_words, int clear_buffer)
{
    int is_wide = 0, char_idx;
    kb_words[41] = 0;
    kb_words[42] = 0;
    if (clear_buffer) {
        OV_S16_AT(kb_words, 162) = 0;
        OV_S16_AT(kb_words, 160) = 0;
        if (WIRELESSMENU_KB_IS_WIDE(kb_words[0]))
            is_wide = 1;
        if (!is_wide) {
            if (kb_words[35])
                for (char_idx = 0; char_idx < kb_words[36]; char_idx++)
                    OV_CPTR(kb_words[35])[char_idx] = 0;
        } else {
            if (kb_words[34])
                for (char_idx = 0; char_idx < kb_words[36]; char_idx++)
                    OV_PTR(short *, kb_words[34])[char_idx] = 0;
        }
        TextBoxCanvas_ClearSurface(kb_words + 44, 0);
    }
}
