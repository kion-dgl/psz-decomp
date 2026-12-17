// FUN_overlay_11__02123008 - readable. matched: src/ov011/FUN_overlay_11__02123008.c
/* Look up the character voice ID for the draft's class and voice option index (0..7), or 0xff. */
#define OV_SELF_02123008
#include "psz_ov011.h"

unsigned char CharCreate_DraftLookupVoiceId(CharCreateDraft *draft, int voice_idx)
{
    if (voice_idx >= 0 && OV_U32(voice_idx) < CHARCREATE_VOICE_COUNT) {
        unsigned int class_id = draft->appearance[0];
        if (class_id < CHARCREATE_CLASS_COUNT)
            return OV_U8(g_CharCreate_VoiceIdTable[class_id][voice_idx].voice_id);
    }
    return 0xff;
}
