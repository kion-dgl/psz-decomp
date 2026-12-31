// FUN_overlay_11__0211ee2c - readable. matched: src/ov011/FUN_overlay_11__0211ee2c.c
/* Populate the soft keyboard from a tagged name record, dispatching by ASCII or UTF-16 tag. */
#define OV_SELF_0211EE2C
#include "psz_ov011.h"

#ifdef __cplusplus
extern "C" {
#endif

void CharCreate_KbSetTaggedName(CharCreateKb *kb, signed char *tagged_name)
{
    if (TaskSlot_IsRecordEmpty(tagged_name))
        return;
    int is_ascii = OV_BOOL_TEST(*tagged_name == 1);
    if (is_ascii)
        CharCreate_KbSetAsciiText(kb, tagged_name + 2, 12);
    else
        CharCreate_KbSetWideText(kb, tagged_name + 2, 6);
}

#ifdef __cplusplus
}
#endif
