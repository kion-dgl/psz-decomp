// FUN_overlay_9__0211fdcc - readable. matched: src/ov009/FUN_overlay_9__0211fdcc.c
/* Construct the lobby-wait submenu, clear sub-BG VRAM, set up PictoChat UI, and draw the initial ticker. */
#define OV_SELF_0211FDCC
#include "psz_ov009.h"

void *OptionMenu_LobbyWaitCtor(char *menu, int role_mode)
{
    OptionMenuCanvasDesc canvas_desc;

    OV_U32_AT(menu, 0) = OV_U32(g_OptionMenu_LobbyWaitVtable);
    OV_S32_AT(menu, 4) = role_mode;
    OV_S32_AT(menu, 8) = 0;
    OV_S32_AT(menu, 12) = 1;
    PaletteFade_Ctor(menu + 16);
    OV_S32_AT(menu, 76) = 90;
    OV_S32_AT(menu, 80) = 0;
    G8SoundSubHandler_Init(menu + 84);
    PictoChatSys_ResetSession();
    TouchMenu_QueueTransition(5);
    PictoMode_SpawnActiveUi();
    AT1_MI_CpuFillFast(0, G10_GxSubBg0ScrPtr(), 2048);
    PaletteFade_UploadBlackPltt(menu + 16, 1);
    AT1_MI_CpuFillFast(0, G10_GxSubBg1ScrPtr(), 2048);
    AT1_MI_CpuFillFast(0, G10_GxSubBg1CharPtr(), 32);
    canvas_desc = g_OptionMenu_LobbyCanvasDesc;
    TextCanvas_InitFromDesc(menu + 16, &canvas_desc);
    TextBoxCanvas_ClearSurface(menu + 16, 0);
    OptionMenu_LobbyWaitSelectMessage(menu, 0);
    return menu;
}
