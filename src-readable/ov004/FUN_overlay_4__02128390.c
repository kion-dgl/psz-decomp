// FUN_overlay_4__02128390 - readable. matched: src/ov004/FUN_overlay_4__02128390.c
/* Clear both technique menu text canvases. */
#define OV_SELF_02128390
#include "psz_ov004.h"

void FieldHud_TechMenuClearCanvasesA(unsigned int *p)
{
    TextBoxCanvas_ClearSurface(OV_VPTR(p[0]), 0);
    TextBoxCanvas_ClearSurface(OV_VPTR(p[1]), 0);
}
