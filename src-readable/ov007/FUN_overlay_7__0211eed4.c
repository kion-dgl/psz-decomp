// FUN_overlay_7__0211eed4 - readable. matched: src/ov007/FUN_overlay_7__0211eed4.c
/* Destroy the roster scroll-list widget's base dialog panel and free its heap allocation. */
#define OV_SELF_0211EED4
#include "psz_ov007.h"

char *ResultScreen_ListWidgetDelete(char *widget)
{
    UiDialogPanel_DtorB(widget);
    psz_delete(widget);
    return widget;
}
