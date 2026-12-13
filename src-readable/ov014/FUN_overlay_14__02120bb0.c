// FUN_overlay_14__02120bb0 - readable. matched: src/ov014/FUN_overlay_14__02120bb0.c
/* Forward cursor navigation when the confirmation dialog is in an interactive Yes/No state. */
#define OV_SELF_02120BB0
#include "psz_ov014.h"

int MainMenu_ConfirmPanelOnMove(MainMenuConfirmPanel *panel, unsigned int input_unused, unsigned int direction)
{
    if (OV_U32(panel->dialog_state) <= 1u)
        return ListCursor_Move(panel, direction, 0, 0);
    return 0;
}
