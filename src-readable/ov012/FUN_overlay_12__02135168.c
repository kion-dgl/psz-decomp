// FUN_overlay_12__02135168 - readable. matched: src/ov012/FUN_overlay_12__02135168.c
/* Format a shop message string and open or update a child confirmation dialog box. */
#define OV_SELF_02135168
#include "psz_ov012_c.h"

void CityFacC_ShopUi_OpenDialog(int *handle, const char *format, unsigned argument, unsigned style, unsigned callback, unsigned cancel, unsigned delay, unsigned result)
{
    char cur_text[256];
    Rec9_02135168 record;
    void *cur_owner;
    if (!format) return;
    TextFmt_Printf(cur_text, 256, format, argument);
    record = *(const Rec9_02135168 *)((unsigned int)g_CityFacC_ShopDialogTemplate);
    record.w[0] = (unsigned)cur_text;
    record.w[2] = style;
    record.w[4] = callback;
    record.w[5] = cancel;
    record.w[6] = delay;
    record.w[8] = result;
    cur_owner = g_CityFacC_ShopListInst;
    if (cur_owner) {
        if (*handle != -1) CityFacC_FacDialog_UpdateById(*handle, cur_owner, &record);
        else *handle = CityFacC_FacDialog_Spawn(cur_owner, &record);
    }
}
