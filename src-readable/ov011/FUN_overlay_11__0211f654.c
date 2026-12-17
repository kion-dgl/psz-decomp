// FUN_overlay_11__0211f654 - readable. matched: src/ov011/FUN_overlay_11__0211f654.c
/* Return horizontal pixel offset (-10 for wide modes 1/3, 0 otherwise) for the keyboard text box. */
#define OV_SELF_0211F654
#include "psz_ov011.h"

#ifdef __cplusplus
extern "C" {
#endif

int CharCreate_KbGetTextXOffset(CharCreateKb *kb)
{
    int mode = OV_S32(kb->input_mode);
    int is_shifted = OV_BOOL_TEST(mode == 1 || mode == 3);
    if (is_shifted)
        return -10;
    return 0;
}

#ifdef __cplusplus
}
#endif
