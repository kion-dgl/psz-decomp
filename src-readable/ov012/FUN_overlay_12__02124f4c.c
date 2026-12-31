// FUN_overlay_12__02124f4c - readable. matched: src/ov012/FUN_overlay_12__02124f4c.c
/* Tick the Password Machine child and return to field menu when complete. */
#define OV_SELF_02124F4C
#define OV012A_V_G8FIELDMENU_OPENMODE_3
#include "psz_ov012_a.h"

void CityFacA_PassMachineScreenUpdate(int *self) { int ready;if(self[1])ready=CityFacA_PassMachineUiUpdate(OV_VPTR(self[1]));else ready=1;if(ready && !self[2]){self[2]=1;G8FieldMenu_OpenMode(g_FieldMenuCtrl,14);} }
