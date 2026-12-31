// FUN_overlay_4__0211fdcc - readable. matched: src/ov004/FUN_overlay_4__0211fdcc.c
/* Switch action palette bank from R-button state and read back the accepted bank. */
#define OV_SELF_0211FDCC
#include "psz_ov004.h"

void FieldHud_PaletteUpdateBank(unsigned int *self)
{
    self[0]=InputPad_TestHeldMask(0x100)!=0;
    ActionPalette_SwitchBank(G8InteractPrompt_Get(),self[0]);
    self[0]=G8InteractPrompt_Consume(G8InteractPrompt_Get());
}
