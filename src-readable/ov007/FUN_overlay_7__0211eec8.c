// FUN_overlay_7__0211eec8 - readable. matched: src/ov007/FUN_overlay_7__0211eec8.c
/* Destroy the roster scroll-list widget's base dialog panel without releasing memory. */
#define OV_SELF_0211EEC8
#include "psz_ov007.h"

char *ResultScreen_ListWidgetDtor(char *widget)
{
    UiDialogPanel_DtorB(widget);
    return widget;
}
