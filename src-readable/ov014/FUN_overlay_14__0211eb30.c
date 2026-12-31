// FUN_overlay_14__0211eb30 - readable. matched: src/ov014/FUN_overlay_14__0211eb30.c
/* Populate the soft keyboard buffer from a non-empty tagged-name record (ASCII or UTF-16). */
#define OV_SELF_0211EB30
#include "psz_ov014.h"

#ifdef __cplusplus
extern "C" {
#endif

void MainMenu_KbSetTaggedName(void *kb, signed char *tagged_name)
{
    int is_ascii;
    if (TaskSlot_IsRecordEmpty(tagged_name))
        return;
    is_ascii = OV_BOOL_TEST(*tagged_name == 1);
    if (is_ascii)
        MainMenu_KbSetAsciiText(kb, tagged_name + 2, 12);
    else
        MainMenu_KbSetWideText(kb, tagged_name + 2, 6);
}

#ifdef __cplusplus
}
#endif
