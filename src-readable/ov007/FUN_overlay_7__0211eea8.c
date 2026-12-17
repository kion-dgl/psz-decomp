// FUN_overlay_7__0211eea8 - readable. matched: src/ov007/FUN_overlay_7__0211eea8.c
/* Construct the roster scroll-list widget in mode 1, install vtable, and clear cached selection. */
#define OV_SELF_0211EEA8
#include "psz_ov007.h"

void *ResultScreen_ListWidgetCtor(unsigned int *widget, unsigned int list_option)
{
    ScrollListUi_Ctor(widget, 1, list_option);
    widget[0] = OV_U32(g_ResultScreen_ListVtable);
    widget[30] = ~0U;
    return widget;
}
