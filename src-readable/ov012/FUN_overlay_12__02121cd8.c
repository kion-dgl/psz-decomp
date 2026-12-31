// FUN_overlay_12__02121cd8 - readable. matched: src/ov012/FUN_overlay_12__02121cd8.c
/* Reset overlay text and open a formatted confirmation prompt dialog. */
#define OV_SELF_02121CD8
#include "psz_ov012_a.h"

void CityFacA_GuildOpenPrompt(int *self, int next, int selection, const char *format, int argument, int a, int b, int c, void (*callback)(void))
{
    CityFacA_OverlayText_Clear();
    CityFacA_GuildShowFormattedDialog(format,argument,a,b,c,0,callback,CityFacA_GuildExt_OnDialogCancel,0);
    self[805]=self[804];self[804]=6;self[811]=next;self[812]=selection;self[803]=0;
}
