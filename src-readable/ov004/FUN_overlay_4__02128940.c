// FUN_overlay_4__02128940 - readable. matched: src/ov004/FUN_overlay_4__02128940.c
/* Reset the technique text-populated flag and clear both text canvases. */
#define OV_SELF_02128940
#include "psz_ov004.h"

void FieldHud_TechMenuClearCanvasesB(unsigned int *p)
{
    p[6]=0;
    TextBoxCanvas_ClearSurface(OV_VPTR(p[0]), 0);
    TextBoxCanvas_ClearSurface(OV_VPTR(p[1]), 0);
}
