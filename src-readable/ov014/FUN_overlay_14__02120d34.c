// FUN_overlay_14__02120d34 - readable. matched: src/ov014/FUN_overlay_14__02120d34.c
/* Clear the dialog text canvas and draw a vertically centered message string. */
#define OV_SELF_02120D34
#include "psz_ov014.h"

void MainMenu_ConfirmPanelSetMsg(MainMenuConfirmPanel *panel, const char *message)
{
    TextBoxCanvas_ClearSurface(panel->text_canvas, 0);
    if (message) {
        int draw_y = (2 - TextLayout_CountLines(message)) * 5;
        TextLayer_DrawControlStr(panel->text_canvas, message, 0x80, draw_y, 2);
    }
}
