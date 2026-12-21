// FUN_overlay_17__021224d4 - readable. matched: src/ov017/FUN_overlay_17__021224d4.c
/* Parse an inline <tag> token (<p_name> or <p>) and expand the active player's name when matched. */
#define OV_SELF_021224D4
#include "psz_ov017.h"

int StoryDialog_ExpandTag(void *dialog_ctrl, char *dst_buf, unsigned int dst_cap, const char *src_tag)
{
    unsigned int save_summary[25];
    char tag_buf[16], name_buf[16];
    int char_idx, tag_kind;
    const char *player_name;

    if (!src_tag || !dst_buf)
        return -1;
    if (*src_tag != '<')
        return -1;
    for (char_idx = 0; char_idx < 16; char_idx++) {
        if (src_tag[char_idx + 1] == '>') {
            tag_buf[char_idx] = 0;
            break;
        }
        tag_buf[char_idx] = src_tag[char_idx + 1];
    }
    tag_buf[15] = 0;
    tag_kind = -1;
    {
        unsigned int guard = g_StoryDialog_TagTableInitGuard;

        if (!(guard & 1)) {
            OV17_VU32_SLOT(g_StoryDialog_TagStringTable, 6) = g_StoryDialog_TagStringTable[4];
            OV17_VU32_SLOT(g_StoryDialog_TagStringTable, 7) = g_StoryDialog_TagStringTable[5];
            OV17_VU32_REF(g_StoryDialog_TagTableInitGuard) = guard | 1;
        }
    }
    for (char_idx = 0; char_idx < 2; char_idx++) {
        if (!PSZ_StrNCmp(g_StoryDialog_TagNameTable[char_idx], tag_buf, 16)) {
            tag_kind = char_idx;
            break;
        }
    }
    switch (tag_kind) {
    case 0:
        PSZ_Str16_Init(save_summary);
        PSZ_Str16_Init(save_summary + 4);
        if (SaveSlot_CopySummaryRecord(EquipBag_GetInstance(), save_summary) == 1) {
            TextTag_CopyNarrow(name_buf, save_summary);
            player_name = name_buf + 2;
            if (player_name && *player_name) {
                PSZ_StrCopyPadControl1(dst_buf, player_name, dst_cap);
                break;
            }
        }
        PSZ_StrCopyPadControl1(dst_buf, OV17_CCHAR_PTR(g_StoryDialog_TagStringTable[3]), dst_cap);
        break;
    case 1:
        break;
    }
    return tag_kind;
}
