// FUN_overlay_4__021251b8 - readable. matched: src/ov004/FUN_overlay_4__021251b8.c
/* Return to inventory browse state on A-button press unless locked by flag 0x10. */
#define OV_SELF_021251B8
#include "psz_ov004.h"

void FieldHud_ItemMenuWaitConfirm(unsigned int *p) {if(!(p[47]&16)&&Pad_IsRepeatPressed(1))FieldHud_ItemMenuSetState(p,3);}
