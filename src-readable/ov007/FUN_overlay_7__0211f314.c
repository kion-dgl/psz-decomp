// FUN_overlay_7__0211f314 - readable. matched: src/ov007/FUN_overlay_7__0211f314.c
/* Allocate and construct a 124-byte roster scroll-list widget with the given option. */
#define OV_SELF_0211F314
#include "psz_ov007.h"

void *ResultScreen_CreateListWidget(int list_option)
{
    void *widget = psz_new(124);

    if (widget)
        widget = ResultScreen_ListWidgetCtor(widget, list_option);
    return widget;
}
