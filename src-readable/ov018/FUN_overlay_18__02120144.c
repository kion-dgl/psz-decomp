// FUN_overlay_18__02120144 - readable. matched: src/ov018/FUN_overlay_18__02120144.c
/* Write texture parameter, palette base, and four quad UV words into a GX command record. */
#define OV_SELF_02120144
#include "psz_ov018.h"

void WirelessMenu_AnimWriteUvQuad(void *unused_player, unsigned int *out_cmd, const unsigned short *key_words)
{
    out_cmd[0] = OV_PTR(const unsigned int *, key_words)[1];
    out_cmd[1] = OV_PTR(const unsigned int *, key_words)[2];
    out_cmd[7] = key_words[6] | (OV_U32(key_words[7]) << 16);
    out_cmd[13] = key_words[6] | (OV_U32(key_words[9]) << 16);
    out_cmd[18] = key_words[8] | (OV_U32(key_words[9]) << 16);
    out_cmd[23] = key_words[8] | (OV_U32(key_words[7]) << 16);
}
