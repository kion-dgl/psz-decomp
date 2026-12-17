// FUN_overlay_12__02125f0c - readable. matched: src/ov012/FUN_overlay_12__02125f0c.c
/* Copy a control-padded prompt string into the dialog box and set dirty bits. */
#define OV_SELF_02125F0C
#define OV012A_V_PSZ_STRCOPYPADCONTROL1_1
#include "psz_ov012_a.h"

void CityFacA_DialogBoxSetText(char *p, const void *text) {if(text){PSZ_StrCopyPadControl1(p+100,text,256);OV012A_DEREF_U32(p+96)|=3;}}
