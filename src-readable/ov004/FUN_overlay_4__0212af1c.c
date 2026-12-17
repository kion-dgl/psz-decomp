// FUN_overlay_4__0212af1c - readable. matched: src/ov004/FUN_overlay_4__0212af1c.c
/* Play cancel SFX and return 1 when B is pressed in the quit confirmation menu. */
#define OV_SELF_0212AF1C
#include "psz_ov004.h"

int FieldHud_QuitMenuCheckCancel(void *unused_receiver) {if(Pad_IsRepeatPressed(2)) {StageAudio_PlayCue(0,1,0,0,-1);return 1;}return 0;}
