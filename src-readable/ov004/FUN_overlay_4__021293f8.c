// FUN_overlay_4__021293f8 - readable. matched: src/ov004/FUN_overlay_4__021293f8.c
/* Return whether the START button was pressed to close the save menu. */
#define OV_SELF_021293F8
#include "psz_ov004.h"

int FieldHud_SaveMenuIsStartPressed(void *unused_receiver) {if(Pad_IsRepeatPressed(8))return 1;return 0;}
