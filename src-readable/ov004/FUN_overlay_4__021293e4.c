// FUN_overlay_4__021293e4 - readable. matched: src/ov004/FUN_overlay_4__021293e4.c
/* Return whether the B button was pressed to cancel the save menu. */
#define OV_SELF_021293E4
#include "psz_ov004.h"

int FieldHud_SaveMenuIsCancelPressed(void *unused_receiver) {if(Pad_IsRepeatPressed(2))return 1;return 0;}
