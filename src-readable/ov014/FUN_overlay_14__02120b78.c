// FUN_overlay_14__02120b78 - readable. matched: src/ov014/FUN_overlay_14__02120b78.c
/* Handle cancel input on the confirmation dialog panel and emit the back/close menu event. */
#define OV_SELF_02120B78
#include "psz_ov014.h"

int MainMenu_ConfirmPanelOnCancel(MainMenuConfirmPanel *panel, short *out_event)
{
    int handled = 0;
    switch (panel->dialog_state) {
    case 0:
    case 1:
    case 5:
        out_event[0] = 4;
        out_event[1] = 2;
        handled = 1;
        break;
    case 3:
        out_event[0] = 4;
        out_event[1] = 0;
        handled = 1;
        break;
    }
    return handled;
}
