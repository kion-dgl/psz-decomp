// FUN_overlay_12__021235f0 - readable. matched: src/ov012/FUN_overlay_12__021235f0.c
/* Return the keycode under the current 2D cursor position, or 0xFFFF. */
#define OV_SELF_021235F0
#define OV012A_V_CITYFACA_SOFTKBDGETCURSOR_2
#include "psz_ov012_a.h"

unsigned int CityFacA_SoftKbdGetHoveredKey(void *p) {unsigned int *record=CityFacA_SoftKbdGetCursor(p);void *data=CityFacA_SoftKbdGetActiveGrid(p);if(data)return CityFacA_KeyGridGetCell(data,record[3],record[4]);return 65535;}
