// FUN_overlay_14__0212026c - readable. matched: src/ov014/FUN_overlay_14__0212026c.c
/* Render character name, class, level, timestamp, and play time (or empty/delete hint) on preview canvas. */
#define OV_SELF_0212026C
#include "psz_ov014.h"

void MainMenu_PreviewDrawInfo(MainMenuPreview *preview, MainMenuCharRecord *record)
{
    unsigned short level_buf[6];
    unsigned short date_buf[20];
    unsigned short playtime_buf[8];
    void *sys_msg_tbl = 0;
    unsigned char pad_stack[0x2c];
    void *class_msg_tbl;
    int is_empty;

    TextBoxCanvas_ClearSurface(preview->text_canvas, 0);
    sys_msg_tbl = MsgTableMgr_GetSlot(0);
    class_msg_tbl = MsgTableMgr_GetSlot(1);
    if (sys_msg_tbl && class_msg_tbl) {
        is_empty = !record->has_character;
        if (is_empty == 0) {
            int digit_len;
            unsigned int total_mins;

            TextLayer_DispatchStr(preview->text_canvas, &record->primary_name, 0, 0, 2);
            TextLayer_DrawControlStr(preview->text_canvas, MsgTable_LookupPair(class_msg_tbl, 1, record->class_id), 0, 10, 2);
            level_buf[0] = 0x4c; /* 'L' */
            level_buf[1] = 0x56; /* 'V' */
            if (TextLayout_FormatDefault(&level_buf[2], 4, record->level) > 0)
                TextLayer_DrawWideStr(preview->text_canvas, level_buf, 0x5a, 10, 2);

            TextLayer_DrawControlStr(preview->text_canvas, MsgTable_LookupPair(sys_msg_tbl, 1, 4), 0, 0x1e, 2);
            AT1_MI_CpuFill8(date_buf, 0, 0x28);
            TextLayout_Format(&date_buf[0], 2, record->timestamp.month, 0x30);
            date_buf[2] = 0x2f; /* '/' */
            TextLayout_Format(&date_buf[3], 2, record->timestamp.day, 0x30);
            date_buf[5] = 0x2f; /* '/' */
            TextLayout_Format(&date_buf[6], 4, record->timestamp.year_offset + 2000, 0x30);
            date_buf[10] = 0xa; /* '\n' */
            TextLayout_Format(&date_buf[11], 2, record->timestamp.hour, 0x30);
            date_buf[13] = 0x3a; /* ':' */
            TextLayout_Format(&date_buf[14], 2, record->timestamp.minute, 0x30);
            TextLayer_DrawWideStr(preview->text_canvas, date_buf, 0, 0x28, 2);

            TextLayer_DrawControlStr(preview->text_canvas, MsgTable_LookupPair(sys_msg_tbl, 1, 5), 0, 0x46, 2);
            total_mins = record->play_time_sec / 60u;
            if (total_mins > 999u)
                total_mins = 999u;
            AT1_MI_CpuFill8(playtime_buf, 0, 0x10);
            digit_len = TextLayout_Format(playtime_buf, 4, OV_S32(total_mins), 0);
            if (digit_len <= 0) {
                playtime_buf[0] = 0x30; /* '0' */
                digit_len = 1;
            } else if (OV_U32(digit_len) > 4u)
                digit_len = 4;
            playtime_buf[digit_len] = 0x3a; /* ':' */
            TextLayout_Format(&playtime_buf[digit_len + 1], 2, OV_S32(record->play_time_sec % 60u), 0x30);
            TextLayer_DrawWideStr(preview->text_canvas, playtime_buf, 0, 0x50, 2);
        } else {
            int active_slot = preview->current_slot;
            if (active_slot != -1 && active_slot != -2)
                TextLayer_DrawControlStr(preview->text_canvas, MsgTable_LookupPair(sys_msg_tbl, 1, 6), 0, 0x28, 2);
            else if (preview->delete_hint_mode) {
                MainMenuHintBuf hint_copy;
                TextBoxCanvas_ClearSurface(preview->text_canvas, 0);
                hint_copy = g_MainMenu_DeleteHintText;
                TextLayer_DrawControlStr(preview->text_canvas, &hint_copy, 0, 0x1e, 2);
            }
        }
    }
}
