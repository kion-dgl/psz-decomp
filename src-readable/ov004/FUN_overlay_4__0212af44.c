// FUN_overlay_4__0212af44 - readable. matched: src/ov004/FUN_overlay_4__0212af44.c
/* Play close SFX and return 1 when START is pressed in the quit confirmation menu. */
#define OV_SELF_0212AF44
#include "psz_ov004.h"

int FieldHud_QuitMenuCheckStart(void *unused_receiver) {if(Pad_IsRepeatPressed(8)) {StageAudio_PlayCue(0,4,0,0,-1);return 1;}return 0;}
