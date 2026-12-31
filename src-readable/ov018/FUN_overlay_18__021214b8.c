// FUN_overlay_18__021214b8 - readable. matched: src/ov018/FUN_overlay_18__021214b8.c
/* Populate the soft keyboard buffer from a tagged ASCII or UTF-16 name record. */
#define OV_SELF_021214B8
#include "psz_ov018.h"

#ifdef __cplusplus
extern "C" {
#endif

void WirelessMenu_KbSetTaggedName(void *kb, signed char *tagged_name)
{
    if (TaskSlot_IsRecordEmpty(tagged_name))
        return;
    int is_ascii = OV_BOOL_TEST(*tagged_name == 1);
    if (is_ascii)
        WirelessMenu_KbSetAsciiText(kb, tagged_name + 2, 12);
    else
        WirelessMenu_KbSetWideText(kb, tagged_name + 2, 6);
}

#ifdef __cplusplus
}
#endif
