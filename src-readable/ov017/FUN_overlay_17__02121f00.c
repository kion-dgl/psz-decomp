// FUN_overlay_17__02121f00 - readable. matched: src/ov017/FUN_overlay_17__02121f00.c
/* Format the next 3-line page of dialogue text into the display buffer and append it to the backlog. */
#define OV_SELF_02121F00
#include "psz_ov017.h"

void StoryDialog_LoadNextPage(char *dialog_ctrl, const char *src_text)
{
    char *prompt_sprite;

    OV17_CCPTR_OFF(dialog_ctrl, 0x230) = src_text;
    if (!OV17_CCPTR_OFF(dialog_ctrl, 0x230) || !*OV17_CCPTR_OFF(dialog_ctrl, 0x230)) {
        StoryEventMgr_ClearMessage(StoryEventMgr_GetInstance(), 0);
        OV17_S32_OFF(dialog_ctrl, 0x104) = 0;
    } else {
        StoryDialog_FormatPageText(
            dialog_ctrl,
            OV17_RAW_OFF(dialog_ctrl, 0x130),
            256,
            OV17_CCPTR_ADDR_OFF(dialog_ctrl, 0x230),
            3);
        OV17_S32_OFF(dialog_ctrl, 0x120) = 0;
        OV17_S32_OFF(dialog_ctrl, 0x124) = 1;
        prompt_sprite = OV_CPTR(StorySpritePool_GetEntry(OV17_U32_OFF(dialog_ctrl, 0xf8)));
        if (prompt_sprite)
            OV17_S32_OFF(prompt_sprite, 0x398) = 0;
        TextBoxCanvas_ClearSurface(dialog_ctrl, 0);
        TextBoxCanvas_ClearSurface(OV17_RAW_OFF(dialog_ctrl, 0xb4), 0);
        crt_memcpy(
            OV17_RAW_OFF2(dialog_ctrl, 0x368, 256 * OV17_S32_OFF(dialog_ctrl, 0xd90)),
            OV17_RAW_OFF(dialog_ctrl, 0x130),
            256);
        OV17_S32_OFF2(dialog_ctrl, 0xd68, 4 * OV17_S32_OFF(dialog_ctrl, 0xd90)) = OV17_S32_OFF(dialog_ctrl, 0x118);
        OV17_S32_OFF(dialog_ctrl, 0xd94) = OV17_S32_OFF(dialog_ctrl, 0xd90);
        OV17_S32_OFF(dialog_ctrl, 0xd90) = OV_S32(OV_U32(OV17_S32_OFF(dialog_ctrl, 0xd90)) + 1) % 10;
    }
}
