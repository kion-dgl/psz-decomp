// FUN_overlay_17__02121b80 - readable. matched: src/ov017/FUN_overlay_17__02121b80.c
/* Format up to 6 dialogue choice strings into the selection menu buffer and play the open animation. */
#define OV_SELF_02121B80
#include "psz_ov017.h"

void StoryDialog_SetSelect(
    StoryDialogSelectView *dialog_ctrl,
    const int *option_ids,
    int opt_count,
    int initial_idx)
{
    StoryNewlineSep sep_copy;
    StoryNewlineSep newline_sep;
    int opt_idx;
    unsigned int cur_len;
    const char *src_cursor;
    void *sprite;

    dialog_ctrl->dialog_mode = 2;
    dialog_ctrl->select_active = 1;
    dialog_ctrl->select_dirty = 1;
    dialog_ctrl->option_text_buf[0] = 0;
    newline_sep = g_StoryDialog_NewlineSep;
    for (opt_idx = 0; opt_idx < opt_count; opt_idx++) {
        if (opt_idx < 6)
            dialog_ctrl->option_msg_ids[opt_idx] = option_ids[opt_idx];
        src_cursor = StoryDialog_LookupMessageText(dialog_ctrl, option_ids[opt_idx]);
        cur_len = PSZ_StrNLen(dialog_ctrl->option_text_buf, 256);
        StoryDialog_FormatPageText(dialog_ctrl, dialog_ctrl->option_text_buf + cur_len, 256 - cur_len, &src_cursor, 1);
        sep_copy = newline_sep;
        PSZ_StrCatControl1(dialog_ctrl->option_text_buf, &sep_copy, 256);
    }
    dialog_ctrl->option_count = opt_count;
    dialog_ctrl->option_y_offset = ((6 - dialog_ctrl->option_count) * 10) / 2;
    dialog_ctrl->selected_index = initial_idx;
    sprite = StorySpritePool_GetEntry(dialog_ctrl->window_sprite_id);
    if (sprite) {
        StorySprite_SetAnimTrack(sprite, 0, 0);
        StageAudio_PlayCue(0, 4, 0, 0, -1);
    }
}
